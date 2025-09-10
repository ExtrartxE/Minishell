/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 11:38:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 09:46:42 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	setup_pipeline_child(struct termios *child_term, char **command)
{
	int		j;
	char	*cleaned;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	tcgetattr(STDIN_FILENO, child_term);
	child_term->c_lflag |= 0001000;
	tcsetattr(STDIN_FILENO, TCSANOW, child_term);
	j = 0;
	while (command[j])
	{
		cleaned = remove_quotes_from_arg(command[j]);
		if (cleaned)
		{
			free(command[j]);
			command[j] = cleaned;
		}
		j++;
	}
	expand_args_variables(command, NULL);
}

void	wait_for_children(pid_t *pids, int block_count, int *last_exit_status)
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

void	restore_signal_handlers(void (*old_sigint)(int),
		void (*old_sigquit)(int), int last_exit_status)
{
	signal(SIGINT, old_sigint);
	signal(SIGQUIT, old_sigquit);
	g_exit_status = last_exit_status;
}

void	prepare_pipeline_child(struct termios *child_term, char **command,
		char **env)
{
	int		j;
	char	*cleaned;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	tcgetattr(STDIN_FILENO, child_term);
	child_term->c_lflag |= 0001000;
	tcsetattr(STDIN_FILENO, TCSANOW, child_term);
	expand_args_variables(command, env);
	j = 0;
	while (command[j])
	{
		cleaned = remove_quotes_from_arg(command[j]);
		if (cleaned)
		{
			free(command[j]);
			command[j] = cleaned;
		}
		j++;
	}
}
