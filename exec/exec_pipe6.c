/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe6.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 11:38:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 11:35:18 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	setup_pipeline_params(t_pipeline_config *config, int pipefd[2][2],
		int *in_fd, t_exec_context_params *params)
{
	if (!prepare_pipeline_execution(config, pipefd, in_fd))
		return (0);
	params->blocks = config->blocks;
	params->block_count = config->block_count;
	params->data = config->data;
	params->pids = config->pids;
	params->heredoc_fds = config->heredoc_fds;
	return (1);
}

static int	execute_pipeline_core(t_pipeline_config *config)
{
	t_cmd_exec_ctx			ctx;
	t_exec_context_params	params;
	int						pipefd[2][2];
	int						in_fd;
	int						i;

	if (!setup_pipeline_params(config, pipefd, &in_fd, &params))
		return (0);
	i = 0;
	while (i < config->block_count)
	{
		if (!setup_pipe_fds(pipefd, i, config->block_count))
			return (0);
		params.i = i;
		params.pipefd[0][0] = pipefd[0][0];
		params.pipefd[0][1] = pipefd[0][1];
		params.pipefd[1][0] = pipefd[1][0];
		params.pipefd[1][1] = pipefd[1][1];
		params.in_fd = &in_fd;
		setup_execution_context(&ctx, &params);
		execute_pipeline_command(&ctx);
		i++;
	}
	return (1);
}

static void	cleanup_pipeline(void (*old_sigint)(int), void (*old_sigquit)(int))
{
	signal(SIGINT, old_sigint);
	signal(SIGQUIT, old_sigquit);
}

int	execute_pipeline_blocks(t_CommandBlock *blocks, int block_count,
		t_data *data, pid_t *pids)
{
	int					heredoc_fds[200];
	void				(*old_sigint)(int);
	void				(*old_sigquit)(int);
	int					last_exit_status;
	t_pipeline_config	config;

	old_sigint = signal(SIGINT, SIG_IGN);
	old_sigquit = signal(SIGQUIT, SIG_IGN);
	if (!prepare_pipeline(blocks, block_count, heredoc_fds, data->env))
	{
		cleanup_pipeline(old_sigint, old_sigquit);
		return (-1);
	}
	config.blocks = blocks;
	config.block_count = block_count;
	config.data = data;
	config.pids = pids;
	config.heredoc_fds = heredoc_fds;
	if (!execute_pipeline_core(&config))
		return (cleanup_pipeline(old_sigint, old_sigquit), -1);
	wait_for_children(pids, block_count, &last_exit_status);
	restore_signal_handlers(old_sigint, old_sigquit, last_exit_status);
	return (0);
}

int	execute_pipeline(t_CommandBlock *blocks, int block_count, t_data *data)
{
	pid_t	pids[200];
	int		result;

	result = execute_pipeline_blocks(blocks, block_count, data, pids);
	if (result < 0)
		return (-1);
	return (0);
}
