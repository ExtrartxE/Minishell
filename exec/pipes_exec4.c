/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_exec4.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:46:43 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 10:46:48 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	create_pipe_child_process(t_pipe_ctx *ctx)
{
	int		valid_cmd;
	pid_t	pid;

	validate_command(ctx, &valid_cmd);
	if (!valid_cmd)
	{
		manage_cmd_pipe_fds(ctx);
		return ;
	}
	pid = fork_child_process(ctx);
	ctx->pids[ctx->i] = pid;
	manage_cmd_pipe_fds(ctx);
}

void	setup_pipe_context(t_pipe_ctx *ctx, t_CommandBlock *blocks, int i,
		t_pipe_params *params)
{
	ctx->blocks = blocks;
	ctx->i = i;
	ctx->block_count = params->block_count;
	ctx->pipefd[0][0] = params->pipefd[0][0];
	ctx->pipefd[0][1] = params->pipefd[0][1];
	ctx->pipefd[1][0] = params->pipefd[1][0];
	ctx->pipefd[1][1] = params->pipefd[1][1];
	ctx->in_fd = *params->in_fd;
	ctx->data = params->data;
	ctx->pids = params->pids;
	ctx->heredoc_fds = params->heredoc_fds;
}

void	process_pipeline_command(t_CommandBlock *blocks, int i,
		t_pipe_params *params)
{
	t_pipe_ctx	ctx;

	setup_pipe_context(&ctx, blocks, i, params);
	create_pipe_child_process(&ctx);
	*params->in_fd = ctx.in_fd;
}

int	setup_pipeline_signals(int *heredoc_fds, int block_count,
		void **old_handlers)
{
	t_pipe_init_context2	ctx;

	signal(SIGINT, SIG_IGN);
	old_handlers[0] = signal(SIGINT, SIG_IGN);
	old_handlers[1] = signal(SIGQUIT, SIG_IGN);
	ctx.pids = NULL;
	ctx.heredoc_fds = heredoc_fds;
	ctx.block_count = block_count;
	ctx.old_sigint = (void (**)(int)) & old_handlers[0];
	ctx.old_sigquit = (void (**)(int)) & old_handlers[1];
	pipes_init_pipe_execution(&ctx);
	return (1);
}

void	init_pipe_fds(int pipefd[2][2])
{
	pipefd[0][0] = -1;
	pipefd[0][1] = -1;
	pipefd[1][0] = -1;
	pipefd[1][1] = -1;
}
