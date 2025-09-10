/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 14:12:12 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 09:53:53 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_echo2(char **args, t_data *data)
{
	char	*command;

	command = build_echo_command(args);
	if (command)
	{
		execute_echo(command, data);
		free(command);
	}
}

void	execute_exit2(char **args, t_token *tokens)
{
	int	in_pipeline;

	in_pipeline = check_in_pipeline(tokens);
	execute_exit(args, in_pipeline);
}

static int	check_and_exec_builtin(t_token *tokens, t_data *data, char **args)
{
	char	*clean_cmd;
	int		is_builtin_flag;

	if (tokens->type != CMD || !tokens->value)
		return (1);
	clean_cmd = remove_quotes_from_arg(tokens->value);
	if (!clean_cmd)
		clean_cmd = ft_strdup(tokens->value);
	if (!clean_cmd)
		return (0);
	is_builtin_flag = is_builtin(clean_cmd);
	free(clean_cmd);
	if (is_builtin_flag)
	{
		execute_builtin_command(args, data, tokens);
		return (1);
	}
	return (0);
}

void	execute_builtin(t_token *tokens, t_data *data)
{
	char	**args;
	int		saved_fds[2];
	int		redir_fds[3];

	setup_command_fds(tokens, saved_fds, redir_fds, data->env);
	args = build_command_args(tokens);
	if (!args)
	{
		close_command_fds(redir_fds, saved_fds);
		return ;
	}
	if (!check_and_exec_builtin(tokens, data, args))
		execute_builtin_command(args, data, tokens);
	close_command_fds(redir_fds, saved_fds);
	free(args);
}

void	handle_simple_redirection(t_token *redir, t_data *data)
{
	char	*delimiter;
	t_delim	delim;
	int		is_last;
	t_token	*last_hd;

	find_heredoc_tokens(data->tokens, &last_hd);
	if (redir->type == HEREDOC && redir->next && redir->next->type == ARG)
	{
		delimiter = redir->next->value;
		delim.num_delimiters = 1;
		delim.delimiters = (char **)malloc(sizeof(char *));
		if (delim.delimiters)
		{
			delim.delimiters[0] = ft_strdup(delimiter);
			is_last = (redir == last_hd);
			handle_heredocs(delim, data->env, is_last);
			free(delim.delimiters[0]);
			free(delim.delimiters);
		}
	}
}
