/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 11:38:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 12:15:11 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	tmp_fd_valid(int tmp_fd)
{
	if (tmp_fd >= 0)
		close(tmp_fd);
	return (1);
}

void	init_basic_execution(pid_t *pids, int *heredoc_fds, int block_count)
{
	int	i;

	i = 0;
	while (i < block_count)
	{
		pids[i] = -1;
		heredoc_fds[i] = -1;
		i++;
	}
}

void	setup_child_io2(t_cmd_exec_ctx *ctx)
{
	t_child_io_ctx	io_ctx;
	t_child_out_ctx	out_ctx;

	io_ctx.heredoc_fd = ctx->heredoc_fds[ctx->i];
	io_ctx.input_file = ctx->blocks[ctx->i].input_file;
	io_ctx.in_fd = *(ctx->in_fd);
	io_ctx.i = ctx->i;
	setup_child_stdin(&io_ctx);
	out_ctx.output_file = ctx->blocks[ctx->i].output_file;
	out_ctx.append_mode = ctx->blocks[ctx->i].append_mode;
	out_ctx.i = ctx->i;
	out_ctx.block_count = ctx->block_count;
	out_ctx.pipefd[0][0] = ctx->pipefd[0][0];
	out_ctx.pipefd[0][1] = ctx->pipefd[0][1];
	out_ctx.pipefd[1][0] = ctx->pipefd[1][0];
	out_ctx.pipefd[1][1] = ctx->pipefd[1][1];
	setup_child_stdout(&out_ctx);
}

void	close_child_handles(t_cmd_exec_ctx *ctx)
{
	t_child_close_ctx	close_ctx;

	close_ctx.heredoc_fds = ctx->heredoc_fds;
	close_ctx.block_count = ctx->block_count;
	close_ctx.in_fd = *(ctx->in_fd);
	close_ctx.pipefd[0][0] = ctx->pipefd[0][0];
	close_ctx.pipefd[0][1] = ctx->pipefd[0][1];
	close_ctx.pipefd[1][0] = ctx->pipefd[1][0];
	close_ctx.pipefd[1][1] = ctx->pipefd[1][1];
	close_child_fds(&close_ctx);
}

void	execute_cmd(t_CommandBlock *block, t_data *data, char *exec_path,
		int is_builtin_cmd)
{
	t_child_cmd_ctx	ctx;

	ctx.block = block;
	ctx.data = data;
	ctx.exec_path = exec_path;
	ctx.is_builtin_cmd = is_builtin_cmd;
	if (block->command)
	{
		expand_args_variables(block->command, data->env);
		remove_quotes_from_args(block->command);
	}
	execute_child_command(&ctx);
}
