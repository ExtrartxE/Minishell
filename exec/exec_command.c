/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:26:56 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 17:27:54 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_output_redirection(t_token *redir)
{
	int	fd;
	int	flags;

	if ((redir->type == TRUNC || redir->type == JOIN) && redir->next
		&& redir->next->type == ARG)
	{
		if (redir->type == TRUNC)
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		else
			flags = O_WRONLY | O_CREAT | O_APPEND;
		fd = open(redir->next->value, flags, 0644);
		if (fd < 0)
		{
			perror(redir->next->value);
			g_exit_status = 1;
		}
		else
			close(fd);
	}
}

void	handle_file_redirection(t_token *redir)
{
	int	fd;

	if (redir->type == TRUNC || redir->type == JOIN)
		handle_output_redirection(redir);
	else if (redir->type == INPUT && redir->next && redir->next->type == ARG)
	{
		fd = open(redir->next->value, O_RDONLY);
		if (fd < 0)
		{
			perror(redir->next->value);
			g_exit_status = 1;
		}
		else
			close(fd);
	}
}

void	process_redirections_only(t_data *data)
{
	t_token	*redir;

	redir = data->tokens;
	while (redir)
	{
		if (check_token_is_redirection(redir) && redir->next
			&& redir->next->type == ARG)
		{
			if (redir->type == HEREDOC)
				handle_simple_redirection(redir, data);
			else
			{
				handle_file_redirection(redir);
			}
		}
		redir = redir->next;
	}
}

void	execute_command_by_type(t_data *data, int has_cmd)
{
	int	has_pipe_flag;

	has_pipe_flag = has_pipe(data->tokens);
	if (has_pipe_flag)
		tokens_to_pipeline(data->tokens, data);
	else if (has_cmd)
	{
		if (data->tokens->type == CMD && is_builtin(data->tokens->value))
			execute_builtin(data->tokens, data);
		else
			execute_external_command(data->tokens, data);
	}
	else
		process_redirections_only(data);
}

void	execute_command(char *command, t_data *data)
{
	int	has_cmd;

	data->tokens = tokenize(command, data->env);
	if (!data->tokens)
		return ;
	check_token_is_cmd(data->tokens, &has_cmd);
	execute_command_by_type(data, has_cmd);
	free_tokens(&data->tokens);
}
