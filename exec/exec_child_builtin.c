/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_child_builtin.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 09:45:23 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 09:47:32 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_echo(char **command, t_data *data)
{
	char	*command_str;

	command_str = build_echo_command(command);
	if (command_str)
	{
		execute_echo(command_str, data);
		free(command_str);
	}
}

static void	execute_builtin_dispatch(char **cmd, t_data *data,
	int in_pipe, char *clean_cmd)
{
	if (ft_strncmp(clean_cmd, "exit", 4) == 0 && ft_strlen(clean_cmd) == 4)
		execute_exit(cmd, in_pipe);
	else if (ft_strncmp(clean_cmd, "pwd", 3) == 0 && ft_strlen(clean_cmd) == 3)
		builtin_pwd();
	else if (ft_strncmp(clean_cmd, "export", 6) == 0
		&& ft_strlen(clean_cmd) == 6)
		builtin_export(cmd, data);
	else if (ft_strncmp(clean_cmd, "unset", 5) == 0
		&& ft_strlen(clean_cmd) == 5)
		builtin_unset(cmd, data);
	else if (ft_strncmp(clean_cmd, "env", 3) == 0 && ft_strlen(clean_cmd) == 3)
		execute_env(cmd, data->env);
	else if (ft_strncmp(clean_cmd, "cd", 2) == 0 && ft_strlen(clean_cmd) == 2)
		execute_cd(cmd, data);
	else if (ft_strncmp(clean_cmd, "echo", 4) == 0 && ft_strlen(clean_cmd) == 4)
		handle_echo(cmd, data);
}

void	execute_child_builtin(char **command, t_data *data, int in_pipe)
{
	char	*clean_cmd;

	if (!command || !command[0])
		exit(1);
	clean_cmd = remove_quotes_from_arg(command[0]);
	if (!clean_cmd)
		clean_cmd = ft_strdup(command[0]);
	if (!clean_cmd)
		exit(1);
	execute_builtin_dispatch(command, data, in_pipe, clean_cmd);
	free(clean_cmd);
	exit(g_exit_status);
}
