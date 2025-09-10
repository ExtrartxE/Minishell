/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe9.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 12:13:23 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 17:42:18 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_pipeline_command(t_cmd_exec_ctx *ctx)
{
	pid_t	pid;

	if (!ctx->blocks[ctx->i].command || !ctx->blocks[ctx->i].command[0]
		|| !ctx->blocks[ctx->i].command[0][0])
	{
		if (ctx->i > 0 && *(ctx->in_fd) != STDIN_FILENO)
			close(*(ctx->in_fd));
		if (ctx->i < ctx->block_count - 1)
		{
			close(ctx->pipefd[ctx->i % 2][1]);
			*(ctx->in_fd) = ctx->pipefd[ctx->i % 2][0];
		}
		return ;
	}
	create_child_process(ctx, &pid);
	ctx->pids[ctx->i] = pid;
	if (ctx->i > 0 && *(ctx->in_fd) != STDIN_FILENO)
		close(*(ctx->in_fd));
	if (ctx->i < ctx->block_count - 1)
	{
		close(ctx->pipefd[ctx->i % 2][1]);
		*(ctx->in_fd) = ctx->pipefd[ctx->i % 2][0];
	}
}

void	setup_child_process(t_child_setup_ctx *ctx)
{
	*ctx->exec_path = NULL;
	*ctx->is_builtin_cmd = 0;
	if (!setup_builtin_args(ctx->block, ctx->block_index, ctx->data->env,
			ctx->is_builtin_cmd))
		return ;
	if (!*ctx->is_builtin_cmd)
		*ctx->exec_path = find_executable(ctx->block->command[0],
				ctx->data->env);
}

void	execute_child_command(t_child_cmd_ctx *ctx)
{
	if (ctx->is_builtin_cmd)
		execute_child_builtin(ctx->block->command, ctx->data, 1);
	else
	{
		if (ctx->exec_path)
		{
			execve(ctx->exec_path, ctx->block->command, ctx->data->env);
			perror("Execution failed");
			free(ctx->exec_path);
		}
		exit(EXIT_FAILURE);
	}
}

void	setup_child_exec_context(t_cmd_exec_ctx *ctx,
		t_child_setup_ctx *setup_ctx, int *is_builtin_cmd, char **exec_path)
{
	setup_ctx->block = &ctx->blocks[ctx->i];
	setup_ctx->block_index = ctx->i;
	setup_ctx->data = ctx->data;
	setup_ctx->is_builtin_cmd = is_builtin_cmd;
	setup_ctx->exec_path = exec_path;
	setup_child_process(setup_ctx);
}

void	create_child_process(t_cmd_exec_ctx *ctx, pid_t *pid)
{
	struct termios		child_term;
	int					is_builtin_cmd;
	char				*exec_path;
	t_child_setup_ctx	setup_ctx;

	setup_child_exec_context(ctx, &setup_ctx, &is_builtin_cmd, &exec_path);
	*pid = fork();
	ctx->data->child_pid = *pid;
	if (*pid == 0)
	{
		setup_pipeline_child(&child_term, ctx->blocks[ctx->i].command);
		setup_child_io2(ctx);
		close_child_handles(ctx);
		execute_cmd(&ctx->blocks[ctx->i], ctx->data, exec_path, is_builtin_cmd);
	}
	else if (*pid < 0)
	{
		if (exec_path)
			free(exec_path);
	}
	else
	{
		if (exec_path)
			free(exec_path);
	}
}
