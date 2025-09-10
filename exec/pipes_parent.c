/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_parent.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:42:46 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/25 15:44:47 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_fork_error(int *heredoc_fds, int block_count, int pipefd[2][2],
		char *exec_path)
{
	int	j;

	perror("Fork failed");
	if (exec_path)
		free(exec_path);
	j = 0;
	while (j < block_count)
	{
		if (heredoc_fds[j] >= 0)
			close(heredoc_fds[j]);
		j++;
	}
	if (pipefd[0][0] >= 0)
		close(pipefd[0][0]);
	if (pipefd[0][1] >= 0)
		close(pipefd[0][1]);
	if (pipefd[1][0] >= 0)
		close(pipefd[1][0]);
	if (pipefd[1][1] >= 0)
		close(pipefd[1][1]);
}

void	cleanup_parent_resources(t_cleanup_context *ctx)
{
	if (ctx->exec_path)
		free(ctx->exec_path);
	if (ctx->current_index > 0 && ctx->in_fd != STDIN_FILENO)
		close(ctx->in_fd);
	if (ctx->current_index < ctx->block_count - 1)
	{
		close(ctx->pipefd[ctx->current_index % 2][1]);
	}
}

void	handle_child_exit_status(int status, int *last_exit_status,
		int *is_signaled, int *signal_type)
{
	if (WIFEXITED(status))
	{
		*last_exit_status = WEXITSTATUS(status);
	}
	else if (WIFSIGNALED(status) && !*is_signaled)
	{
		*is_signaled = 1;
		*signal_type = WTERMSIG(status);
		*last_exit_status = 128 + *signal_type;
	}
}

void	pipes_wait_children(pid_t *pids, int block_count, int *last_exit_status)
{
	int	i;
	int	status;
	int	is_signaled;
	int	signal_type;

	is_signaled = 0;
	signal_type = 0;
	i = 0;
	while (i < block_count)
	{
		if (pids[i] > 0)
		{
			waitpid(pids[i], &status, 0);
			handle_child_exit_status(status, last_exit_status, &is_signaled,
				&signal_type);
		}
		i++;
	}
	if (is_signaled)
	{
		if (signal_type == SIGQUIT)
			write(STDOUT_FILENO, "Quit (core dumped)\n", 19);
		else if (signal_type == SIGINT)
			write(STDOUT_FILENO, "\n", 1);
	}
}

void	pipes_restore_signal_handlers(void (*old_sigint)(int),
		void (*old_sigquit)(int), int last_exit_status)
{
	signal(SIGINT, old_sigint);
	signal(SIGQUIT, old_sigquit);
	g_exit_status = last_exit_status;
}
