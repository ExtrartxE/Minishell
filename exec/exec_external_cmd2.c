/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external_cmd2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:34:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/29 19:46:52 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	prepare_child_process(int redir_fds[3])
{
	struct termios	child_term;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	tcgetattr(STDIN_FILENO, &child_term);
	child_term.c_lflag |= 0001000;
	tcsetattr(STDIN_FILENO, TCSANOW, &child_term);
	if (redir_fds[2] != -1)
	{
		dup2(redir_fds[2], STDIN_FILENO);
		close(redir_fds[2]);
	}
	else if (redir_fds[0] != -1)
	{
		dup2(redir_fds[0], STDIN_FILENO);
		close(redir_fds[0]);
	}
	if (redir_fds[1] != -1)
	{
		dup2(redir_fds[1], STDOUT_FILENO);
		close(redir_fds[1]);
	}
}

void	execute_child_process(char **args, char *exec_path, int redir_fds[3],
		t_data *data)
{
	int	i;

	prepare_child_process(redir_fds);
	expand_args_variables(args, data->env);
	remove_quotes_from_args(args);
	execve(exec_path, args, data->env);
	perror("execve");
	i = 0;
	while (args[i])
		free(args[i++]);
	free(args);
	free(exec_path);
	exit(126);
}

void	handle_child_exit(int status)
{
	if (WIFEXITED(status))
		g_exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		g_exit_status = 128 + WTERMSIG(status);
		if (WTERMSIG(status) == SIGQUIT)
			write(STDOUT_FILENO, "Quit (core dumped)\n", 19);
		else if (WTERMSIG(status) == SIGINT)
			write(STDOUT_FILENO, "\n", 1);
	}
}

void	close_parent_fds(int redir_fds[3])
{
	if (redir_fds[0] != -1)
		close(redir_fds[0]);
	if (redir_fds[1] != -1)
		close(redir_fds[1]);
	if (redir_fds[2] != -1)
		close(redir_fds[2]);
}

void	execute_parent_process(pid_t pid, int redir_fds[3],
		struct termios *orig_term, void *sig_handlers[2])
{
	int	status;

	close_parent_fds(redir_fds);
	waitpid(pid, &status, 0);
	tcsetattr(STDIN_FILENO, TCSANOW, orig_term);
	signal(SIGINT, sig_handlers[0]);
	signal(SIGQUIT, sig_handlers[1]);
	handle_child_exit(status);
}
