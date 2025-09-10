/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe8.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 12:13:26 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 11:37:42 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	setup_child_stdin(t_child_io_ctx *ctx)
{
	int	fd;

	if (ctx->input_file)
	{
		fd = open(ctx->input_file, O_RDONLY);
		if (fd < 0)
		{
			perror("Input redirection failed");
			exit(EXIT_FAILURE);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (ctx->heredoc_fd >= 0)
		dup2(ctx->heredoc_fd, STDIN_FILENO);
	else if (ctx->i > 0)
	{
		dup2(ctx->in_fd, STDIN_FILENO);
	}
}

void	setup_child_stdout(t_child_out_ctx *ctx)
{
	int	fd;
	int	flags;

	if (ctx->output_file)
	{
		if (ctx->append_mode)
			flags = O_WRONLY | O_CREAT | O_APPEND;
		else
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		fd = open(ctx->output_file, flags, 0644);
		if (fd < 0)
		{
			perror("Output redirection failed");
			exit(EXIT_FAILURE);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	else if (ctx->i < ctx->block_count - 1)
		dup2(ctx->pipefd[ctx->i % 2][1], STDOUT_FILENO);
}

void	close_child_fds(t_child_close_ctx *ctx)
{
	int	j;

	j = 0;
	while (j < ctx->block_count)
	{
		if (ctx->heredoc_fds[j] >= 0)
			close(ctx->heredoc_fds[j]);
		j++;
	}
	if (ctx->in_fd != STDIN_FILENO)
		close(ctx->in_fd);
	if (ctx->pipefd[0][0] >= 0)
		close(ctx->pipefd[0][0]);
	if (ctx->pipefd[0][1] >= 0)
		close(ctx->pipefd[0][1]);
	if (ctx->pipefd[1][0] >= 0)
		close(ctx->pipefd[1][0]);
	if (ctx->pipefd[1][1] >= 0)
		close(ctx->pipefd[1][1]);
}

void	cleanup_heredocs(int *heredoc_fds, int block_count)
{
	int	i;

	i = 0;
	while (i < block_count)
	{
		if (heredoc_fds[i] >= 0)
			close(heredoc_fds[i]);
		i++;
	}
}

void	handle_command_execution(t_cmd_exec_ctx *ctx)
{
	execute_pipeline_command(ctx);
}
