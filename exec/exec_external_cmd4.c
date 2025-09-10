/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external_cmd4.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 12:10:21 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 12:10:27 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	prepare_external_command(t_external_cmd_params *params)
{
	if (!setup_redirections(params->tokens, params->redir_fds,
			params->data->env))
		return (0);
	if (!setup_external_args(params->tokens, params->args))
	{
		close_parent_fds(params->redir_fds);
		return (0);
	}
	*(params->exec_path) = find_executable((*(params->args))[0],
			params->data->env);
	if (!*(params->exec_path))
	{
		handle_command_not_found(*(params->args), *(params->exec_path),
			params->redir_fds);
		return (0);
	}
	return (1);
}

void	collect_command_args_dup(t_token *tokens, char **args, int arg_count)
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
				args[i++] = ft_strdup(current->value);
		}
		current = current->next;
	}
	args[i] = NULL;
}

char	**build_external_args(t_token *tokens)
{
	int		arg_count;
	char	**args;

	arg_count = count_command_args(tokens);
	args = malloc(sizeof(char *) * (arg_count + 1));
	if (!args)
		return (NULL);
	collect_command_args_dup(tokens, args, arg_count);
	return (args);
}

void	remove_quotes_from_args(char **args)
{
	int		i;
	char	*cleaned;

	i = 0;
	while (args[i])
	{
		cleaned = remove_quotes_from_arg(args[i]);
		if (cleaned)
		{
			free(args[i]);
			args[i] = cleaned;
		}
		i++;
	}
}

int	setup_external_args(t_token *tokens, char ***args)
{
	*args = build_external_args(tokens);
	if (!*args)
		return (0);
	if ((*args)[0] == NULL)
	{
		free(*args);
		return (0);
	}
	remove_quotes_from_args(*args);
	return (1);
}
