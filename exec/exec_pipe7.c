/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe7.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:51:02 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 17:42:24 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_pipe_arrays(int pipefd[2][2], int *heredoc_fds, int max_blocks)
{
	int	i;

	pipefd[0][0] = -1;
	pipefd[0][1] = -1;
	pipefd[1][0] = -1;
	pipefd[1][1] = -1;
	i = 0;
	while (i < max_blocks)
	{
		heredoc_fds[i] = -1;
		i++;
	}
}

int	prepare_pipeline(t_CommandBlock *blocks, int block_count,
		int *heredoc_fds, char **env)
{
	if (!setup_heredocs(blocks, block_count, heredoc_fds, env))
		return (0);
	return (1);
}

int	prepare_pipeline_execution(t_pipeline_config *config,
		int pipefd[2][2], int *in_fd)
{
	init_pipe_arrays(pipefd, config->heredoc_fds, config->block_count);
	*in_fd = STDIN_FILENO;
	return (1);
}

void	setup_execution_context(t_cmd_exec_ctx *ctx,
		t_exec_context_params *params)
{
	ctx->blocks = params->blocks;
	ctx->i = params->i;
	ctx->block_count = params->block_count;
	ctx->pipefd[0][0] = params->pipefd[0][0];
	ctx->pipefd[0][1] = params->pipefd[0][1];
	ctx->pipefd[1][0] = params->pipefd[1][0];
	ctx->pipefd[1][1] = params->pipefd[1][1];
	ctx->in_fd = params->in_fd;
	ctx->data = params->data;
	ctx->pids = params->pids;
	ctx->heredoc_fds = params->heredoc_fds;
}
