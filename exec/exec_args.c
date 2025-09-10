/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_args.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:31:32 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/24 10:31:54 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_is_redirection_target(t_token *tokens, t_token *current)
{
	t_token	*prev;
	int		is_redir_target;

	is_redir_target = 0;
	prev = tokens;
	while (prev && prev != current)
	{
		if ((prev->type == INPUT || prev->type == HEREDOC
				|| prev->type == TRUNC || prev->type == JOIN)
			&& prev->next == current)
		{
			is_redir_target = 1;
			break ;
		}
		prev = prev->next;
	}
	return (is_redir_target);
}

int	count_command_args(t_token *tokens)
{
	t_token	*current;
	int		arg_count;
	int		is_redir_target;

	arg_count = 0;
	current = tokens;
	while (current)
	{
		if (current->type == CMD || current->type == ARG)
		{
			is_redir_target = check_is_redirection_target(tokens, current);
			if (!is_redir_target)
				arg_count++;
		}
		current = current->next;
	}
	return (arg_count);
}

void	collect_command_args(t_token *tokens, char **args, int arg_count)
{
	t_token	*current;
	int		i;
	int		is_redir_target;

	i = 0;
	current = tokens;
	while (current && i < arg_count)
	{
		if (current->type == CMD || current->type == ARG)
		{
			is_redir_target = check_is_redirection_target(tokens, current);
			if (!is_redir_target)
				args[i++] = current->value;
		}
		current = current->next;
	}
	args[i] = NULL;
}

char	**build_command_args(t_token *tokens)
{
	int		arg_count;
	char	**args;

	arg_count = count_command_args(tokens);
	args = malloc(sizeof(char *) * (arg_count + 1));
	if (!args)
		return (NULL);
	collect_command_args(tokens, args, arg_count);
	return (args);
}

char	*build_echo_command(char **args)
{
	char	*command;
	char	*tmp;
	int		j;

	command = ft_strdup(args[0]);
	if (!command)
		return (NULL);
	j = 1;
	while (args[j])
	{
		tmp = command;
		command = ft_strjoin(command, " ");
		free(tmp);
		if (!command)
			return (NULL);
		tmp = command;
		command = ft_strjoin(command, args[j]);
		free(tmp);
		if (!command)
			return (NULL);
		j++;
	}
	return (command);
}
