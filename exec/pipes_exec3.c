/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_exec3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:51:22 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 11:31:31 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	execute_command_in_child(t_child_ctx *child_ctx, t_pipe_ctx *ctx)
{
	char	*exec_path;
	int		is_builtin_cmd;

	is_builtin_cmd = is_builtin_command(&ctx->blocks[ctx->i]);
	if (is_builtin_cmd)
	{
		pipes_child_execute_builtin(child_ctx->command, ctx->data, 1);
	}
	else
	{
		exec_path = find_executable(child_ctx->command[0], ctx->data->env);
		if (exec_path)
		{
			execve(exec_path, child_ctx->command, ctx->data->env);
			perror("Execution failed");
			free(exec_path);
		}
		exit(EXIT_FAILURE);
	}
}

void	execute_child_cmd(t_pipe_ctx *ctx)
{
	t_child_ctx	child_ctx;

	prepare_child_environment(ctx, &child_ctx);
	execute_command_in_child(&child_ctx, ctx);
}

void	validate_command(t_pipe_ctx *ctx, int *valid_cmd)
{
	char	*cmd_path;
	int		is_builtin_cmd;

	*valid_cmd = 0;
	if (!ctx->blocks[ctx->i].command || !ctx->blocks[ctx->i].command[0]
		|| !ctx->blocks[ctx->i].command[0][0])
		return ;
	is_builtin_cmd = is_builtin_command(&ctx->blocks[ctx->i]);
	if (is_builtin_cmd)
		*valid_cmd = 1;
	else
	{
		cmd_path = find_executable(ctx->blocks[ctx->i].command[0],
				ctx->data->env);
		if (!cmd_path)
		{
			ft_printf("minishell: %s: command not found\n",
				ctx->blocks[ctx->i].command[0]);
			return ;
		}
		free(cmd_path);
		*valid_cmd = 1;
	}
}

pid_t	fork_child_process(t_pipe_ctx *ctx)
{
	pid_t	pid;

	pid = fork();
	ctx->data->child_pid = pid;
	if (pid == 0)
		execute_child_cmd(ctx);
	else if (pid < 0)
		perror("Fork failed");
	return (pid);
}

void	manage_cmd_pipe_fds(t_pipe_ctx *ctx)
{
	if (ctx->i > 0 && ctx->in_fd != STDIN_FILENO)
		close(ctx->in_fd);
	if (ctx->i < ctx->block_count - 1)
	{
		close(ctx->pipefd[ctx->i % 2][1]);
		ctx->in_fd = ctx->pipefd[ctx->i % 2][0];
	}
}
