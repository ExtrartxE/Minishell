/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builting_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 16:53:04 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 17:01:54 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	add_argument(t_cmd *cmd, char *value)
{
	char	*clean_value;

	if (!cmd || !value)
		return ;
	clean_value = remove_quotes_from_arg(value);
	if (!clean_value)
		return ;
	if (!add_argument_to_cmd(cmd, clean_value))
		return ;
}

static t_cmd	*create_new_cmd_init(void)
{
	t_cmd	*new;

	new = malloc(sizeof(t_cmd));
	if (!new)
		return (NULL);
	new->args = malloc(sizeof(char *));
	if (!new->args)
	{
		free(new);
		return (NULL);
	}
	new->args[0] = NULL;
	new->redirs = NULL;
	new->pipe_in = -1;
	new->pipe_out = -1;
	new->next = NULL;
	return (new);
}

static void	handle_token(t_cmd **cur, t_token **tmp)
{
	if (!cur || !*cur || !tmp || !*tmp)
		return ;
	if ((*tmp)->type >= INPUT && (*tmp)->type <= JOIN && (*tmp)->next)
	{
		add_redirection(*cur, *tmp, (*tmp)->next);
		*tmp = (*tmp)->next->next;
	}
	else if ((*tmp)->type == ARG || (*tmp)->type == CMD)
	{
		if ((*cur)->redirs == NULL || (*tmp)->value != (*cur)->redirs->file)
		{
			add_argument(*cur, (*tmp)->value);
		}
		*tmp = (*tmp)->next;
	}
	else
	{
		*tmp = (*tmp)->next;
	}
}

static t_cmd	*add_new_cmd(t_cmd **head, t_cmd **cur)
{
	t_cmd	*new;

	new = create_new_cmd_init();
	if (!new)
	{
		free_commands(head);
		return (NULL);
	}
	if (!*head)
		*head = new;
	else
		(*cur)->next = new;
	*cur = new;
	return (new);
}

t_cmd	*build_command_list(t_token *tokens)
{
	t_cmd	*head;
	t_cmd	*current;
	t_token	*tmp;

	head = NULL;
	current = NULL;
	tmp = tokens;
	while (tmp)
	{
		if (!head || (tmp->type == PIPE && tmp->next))
		{
			if (!add_new_cmd(&head, &current))
			{
				free_tokens(&tokens);
				free_commands(&head);
				return (NULL);
			}
			if (tmp->type == PIPE)
				tmp = tmp->next;
		}
		handle_token(&current, &tmp);
	}
	free_tokens(&tokens);
	return (head);
}
