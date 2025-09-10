/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_check2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 09:32:33 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 09:39:30 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_clean_cmd(const char *cmd)
{
	char	*clean;

	clean = remove_quotes_from_arg(cmd);
	if (!clean)
		clean = ft_strdup(cmd);
	return (clean);
}

static int	is_pwd_export_unset_echo(char *cmd)
{
	if (ft_strncmp(cmd, "pwd", 3) == 0 && ft_strlen(cmd) == 3)
		return (1);
	if (ft_strncmp(cmd, "export", 6) == 0 && ft_strlen(cmd) == 6)
		return (1);
	if (ft_strncmp(cmd, "unset", 5) == 0 && ft_strlen(cmd) == 5)
		return (1);
	if (ft_strncmp(cmd, "echo", 4) == 0 && ft_strlen(cmd) == 4)
		return (1);
	return (0);
}

static int	is_cd_env_exit(char *cmd)
{
	if (ft_strncmp(cmd, "exit", 4) == 0 && ft_strlen(cmd) == 4)
		return (1);
	if (ft_strncmp(cmd, "env", 3) == 0 && ft_strlen(cmd) == 3)
		return (1);
	if (ft_strncmp(cmd, "cd", 2) == 0 && ft_strlen(cmd) == 2)
		return (1);
	return (0);
}

int	is_builtin(const char *cmd)
{
	char	*clean_cmd;
	int		result;

	clean_cmd = get_clean_cmd(cmd);
	if (!clean_cmd)
		return (0);
	result = is_pwd_export_unset_echo(clean_cmd)
		|| is_cd_env_exit(clean_cmd);
	free(clean_cmd);
	return (result);
}
