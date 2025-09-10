/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:34:46 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 14:09:07 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	prepare_heredoc_params(t_heredoc_params *params, int fd[2],
		t_heredoc_setup *setup)
{
	params->fd[0] = fd[0];
	params->fd[1] = fd[1];
	params->delimiter = setup->delimiter;
	params->is_last_heredoc = setup->is_last_heredoc;
	params->env = setup->env;
	params->expand_vars = setup->expand_vars;
}

static int	prepare_heredoc(t_delim delim, int fd[2], t_heredoc_setup *setup,
		char **delimiter)
{
	int	expand_vars;

	if (!validate_heredoc_args(delim))
		return (-1);
	*delimiter = process_heredoc_delimiter(delim.delimiters[0], &expand_vars);
	if (!*delimiter)
		return (-1);
	if (!create_heredoc_pipe(fd))
	{
		free(*delimiter);
		return (-1);
	}
	setup->delimiter = *delimiter;
	setup->expand_vars = expand_vars;
	return (0);
}

static int	execute_heredoc(t_heredoc_params *params, int fd[2], pid_t *pid)
{
	(void)fd[2];
	*pid = fork();
	if (*pid == 0)
		handle_heredoc_child(params);
	else if (*pid < 0)
		return (-1);
	return (0);
}

int	handle_heredocs(t_delim delim, char **env, int is_last_heredoc)
{
	t_heredoc_state	state;

	state.setup.is_last_heredoc = is_last_heredoc;
	state.setup.env = env;
	if (prepare_heredoc(delim, state.fd, &state.setup, &state.delimiter) == -1)
		return (-1);
	tcgetattr(STDIN_FILENO, &state.orig_term);
	setup_heredoc_signals(&state.old_sigint, &state.old_sigquit);
	prepare_heredoc_params(&state.params, state.fd, &state.setup);
	if (execute_heredoc(&state.params, state.fd, &state.pid) == -1)
	{
		free(state.delimiter);
		return (handle_heredoc_fork_error(state.delimiter, state.fd,
				state.old_sigint, state.old_sigquit));
	}
	handle_heredoc_parent(state.pid, state.fd, &state.status);
	restore_heredoc_signals(state.old_sigint, state.old_sigquit);
	tcsetattr(STDIN_FILENO, TCSANOW, &state.orig_term);
	free(state.delimiter);
	return (process_heredoc_status(state.status, state.fd));
}
