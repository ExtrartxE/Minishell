/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_exec2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:51:16 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 10:39:34 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	setup_child_io(t_pipe_ctx *ctx)
{
	int		heredoc_fd;
	char	*input_file;
	int		fd;

	heredoc_fd = ctx->heredoc_fds[ctx->i];
	input_file = ctx->blocks[ctx->i].input_file;
	if (heredoc_fd >= 0)
		dup2(heredoc_fd, STDIN_FILENO);
	else if (input_file)
	{
		fd = open(input_file, O_RDONLY);
		if (fd < 0)
		{
			perror("Input redirection failed");
			exit(EXIT_FAILURE);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (ctx->i > 0)
		dup2(ctx->in_fd, STDIN_FILENO);
}

int	get_file_flags(int append_mode)
{
	if (append_mode)
		return (O_WRONLY | O_CREAT | O_APPEND);
	return (O_WRONLY | O_CREAT | O_TRUNC);
}

void	setup_output_redirection(t_child_out_ctx *ctx, int fd, char *clean_name)
{
	if (fd < 0)
	{
		perror(ctx->output_file);
		if (ctx->i < ctx->block_count - 1)
		{
			dup2(ctx->pipefd[ctx->i % 2][1], STDOUT_FILENO);
		}
	}
	else
	{
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	if (clean_name)
		free(clean_name);
}

void	setup_child_output(t_child_out_ctx *ctx)
{
	int		fd;
	int		flags;
	char	*clean_name;

	if (ctx->output_file)
	{
		if (ctx->append_mode)
			flags = O_WRONLY | O_CREAT | O_APPEND;
		else
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		clean_name = remove_quotes_from_arg(ctx->output_file);
		if (clean_name)
			fd = open(clean_name, flags, 0644);
		else
			fd = open(ctx->output_file, flags, 0644);
		setup_output_redirection(ctx, fd, clean_name);
	}
	else if (ctx->i < ctx->block_count - 1)
	{
		dup2(ctx->pipefd[ctx->i % 2][1], STDOUT_FILENO);
	}
}

void	close_all_pipe_fds(t_pipe_ctx *ctx)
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
