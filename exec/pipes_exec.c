/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 11:38:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 09:30:17 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	configure_child_process(t_child_ctx *ctx)
{
	int		j;
	char	*cleaned;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	tcgetattr(STDIN_FILENO, &ctx->child_term);
	ctx->child_term.c_lflag |= 0001000;
	tcsetattr(STDIN_FILENO, TCSANOW, &ctx->child_term);
	j = 0;
	while (ctx->command[j])
	{
		cleaned = remove_quotes_from_arg(ctx->command[j]);
		if (cleaned)
		{
			free(ctx->command[j]);
			ctx->command[j] = cleaned;
		}
		j++;
	}
}

static void	init_pipeline_resources(t_pipeline_context *context)
{
	int	i;

	i = 0;
	while (i < 2)
	{
		context->pipefd[i][0] = -1;
		context->pipefd[i][1] = -1;
		i++;
	}
	i = 0;
	while (i < 200)
	{
		context->heredoc_fds[i] = -1;
		i++;
	}
}

static void	prepare_pipeline_params(t_pipe_params *params,
		t_pipeline_context *context, t_data *data, pid_t *pids)
{
	params->block_count = context->block_count;
	params->pipefd[0][0] = context->pipefd[0][0];
	params->pipefd[0][1] = context->pipefd[0][1];
	params->pipefd[1][0] = context->pipefd[1][0];
	params->pipefd[1][1] = context->pipefd[1][1];
	params->data = data;
	params->pids = pids;
	params->heredoc_fds = context->heredoc_fds;
}

void	process_pipeline(t_CommandBlock *blocks, int block_count, t_data *data,
		pid_t *pids)
{
	int					i;
	t_pipeline_context	context;
	t_pipe_params		params;

	context.blocks = blocks;
	context.block_count = block_count;
	context.data = data;
	context.pids = pids;
	init_pipeline_resources(&context);
	if (!setup_heredocs(blocks, block_count, context.heredoc_fds, data->env))
		return ;
	prepare_pipeline_params(&params, &context, data, pids);
	i = 0;
	while (i < block_count)
	{
		if (!setup_pipe_fds(context.pipefd, i, block_count))
			return ;
		process_pipeline_command(blocks, i, &params);
		i++;
	}
	pipes_cleanup_heredocs(context.heredoc_fds, block_count);
}

int	pipes_execute_pipeline(t_CommandBlock *blocks, int block_count,
		t_data *data)
{
	pid_t	pids[200];
	int		last_exit_status;
	void	(*old_sigint)(int);
	void	(*old_sigquit)(int);

	last_exit_status = 0;
	old_sigint = NULL;
	old_sigquit = NULL;
	process_pipeline(blocks, block_count, data, pids);
	pipes_wait_children(pids, block_count, &last_exit_status);
	pipes_restore_signal_handlers(old_sigint, old_sigquit, last_exit_status);
	return (0);
}
