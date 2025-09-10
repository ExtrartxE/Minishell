/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_child.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:42:21 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 17:49:44 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	pipes_child_close_fds(int *heredoc_fds, int block_count, int in_fd,
		int pipefd[2][2])
{
	int	j;

	j = 0;
	while (j < block_count)
	{
		if (heredoc_fds[j] >= 0)
			close(heredoc_fds[j]);
		j++;
	}
	if (in_fd != STDIN_FILENO)
		close(in_fd);
	if (pipefd[0][0] >= 0)
		close(pipefd[0][0]);
	if (pipefd[0][1] >= 0)
		close(pipefd[0][1]);
	if (pipefd[1][0] >= 0)
		close(pipefd[1][0]);
	if (pipefd[1][1] >= 0)
		close(pipefd[1][1]);
}

void	execute_builtin_command_pipe(char *clean_cmd, char **command,
		t_data *data, int in_pipe)
{
	char	*command_str;

	if (ft_strncmp(clean_cmd, "exit", 4) == 0 && ft_strlen(clean_cmd) == 4)
		execute_exit(command, in_pipe);
	else if (ft_strncmp(clean_cmd, "pwd", 3) == 0 && ft_strlen(clean_cmd) == 3)
		builtin_pwd();
	else if (ft_strncmp(clean_cmd, "export", 6) == 0
		&& ft_strlen(clean_cmd) == 6)
		builtin_export(command, data);
	else if (ft_strncmp(clean_cmd, "unset", 5) == 0
		&& ft_strlen(clean_cmd) == 5)
		builtin_unset(command, data);
	else if (ft_strncmp(clean_cmd, "env", 3) == 0 && ft_strlen(clean_cmd) == 3)
		execute_env(command, data->env);
	else if (ft_strncmp(clean_cmd, "cd", 2) == 0 && ft_strlen(clean_cmd) == 2)
		execute_cd(command, data);
	else if (ft_strncmp(clean_cmd, "echo", 4) == 0 && ft_strlen(clean_cmd) == 4)
	{
		command_str = build_echo_command(command);
		if (command_str)
		{
			execute_echo(command_str, data);
			free(command_str);
		}
	}
}

void	pipes_child_execute_builtin(char **command, t_data *data, int in_pipe)
{
	char	*clean_cmd;

	if (!command || !command[0])
		exit(1);
	clean_cmd = remove_quotes_from_arg(command[0]);
	if (!clean_cmd)
		clean_cmd = ft_strdup(command[0]);
	if (!clean_cmd)
		exit(1);
	execute_builtin_command_pipe(clean_cmd, command, data, in_pipe);
	free(clean_cmd);
	exit(g_exit_status);
}

void	pipes_child_setup_process(struct termios *child_term, char **command)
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
		cleaned = process_quoted_arg(command[j]);
		if (cleaned)
		{
			free(command[j]);
			command[j] = cleaned;
		}
		j++;
	}
}
