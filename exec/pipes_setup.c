/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_setup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:41:45 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 12:01:03 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	pipes_setup_heredocs(t_CommandBlock *blocks, int block_count,
		int *heredoc_fds, char **env)
{
	int		i;
	t_delim	delim;

	i = 0;
	while (i < block_count)
	{
		if (blocks[i].heredoc_delimiter)
		{
			delim.num_delimiters = 1;
			delim.delimiters = malloc(sizeof(char *));
			if (!delim.delimiters)
				return (0);
			delim.delimiters[0] = ft_strdup(blocks[i].heredoc_delimiter);
			heredoc_fds[i] = handle_heredocs(delim, env, 1);
			free(delim.delimiters[0]);
			free(delim.delimiters);
			if (heredoc_fds[i] < 0)
				return (close_heredocs_on_fail(i, heredoc_fds));
		}
		i++;
	}
	return (1);
}

int	setup_builtin_args2(t_CommandBlock *block, char **env, int *is_builtin_cmd)
{
	*is_builtin_cmd = is_builtin(block->command[0]);
	if (!*is_builtin_cmd)
	{
		if (!find_executable(block->command[0], env))
		{
			ft_printf("minishell: %s: command not found\n", block->command[0]);
			return (0);
		}
	}
	return (1);
}

void	pipes_cleanup_heredocs(int *heredoc_fds, int block_count)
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

void	setup_signal_handlers_for_pipe(t_pipe_init_context2 *ctx)
{
	*(ctx->old_sigint) = signal(SIGINT, SIG_IGN);
	*(ctx->old_sigquit) = signal(SIGQUIT, SIG_IGN);
}

void	pipes_init_pipe_execution(t_pipe_init_context2 *ctx)
{
	int	i;

	i = 0;
	setup_signal_handlers_for_pipe(ctx);
	while (i < ctx->block_count)
	{
		if (ctx->pids)
			ctx->pids[i] = -1;
		i++;
	}
	process_heredoc_setup(ctx->block_count, ctx->heredoc_fds);
}
