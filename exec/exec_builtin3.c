/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 09:50:53 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 09:54:22 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_echo_exit(char **args, t_data *data,
	t_token *tokens, char *cmd)
{
	if (ft_strncmp(cmd, "echo", 4) == 0 && ft_strlen(cmd) == 4)
		execute_echo2(args, data);
	else if (ft_strncmp(cmd, "exit", 4) == 0 && ft_strlen(cmd) == 4)
		execute_exit2(args, tokens);
}

static void	execute_builtin_dispatch(char **args, t_data *data,
	t_token *tokens, char *cmd)
{
	if (ft_strncmp(cmd, "pwd", 3) == 0 && ft_strlen(cmd) == 3)
		builtin_pwd();
	else if (ft_strncmp(cmd, "export", 6) == 0 && ft_strlen(cmd) == 6)
		builtin_export(args, data);
	else if (ft_strncmp(cmd, "unset", 5) == 0 && ft_strlen(cmd) == 5)
		builtin_unset(args, data);
	else if (ft_strncmp(cmd, "env", 3) == 0 && ft_strlen(cmd) == 3)
		execute_env(args, data->env);
	else if (ft_strncmp(cmd, "cd", 2) == 0 && ft_strlen(cmd) == 2)
		execute_cd(args, data);
	else
		handle_echo_exit(args, data, tokens, cmd);
}

void	execute_builtin_command(char **args, t_data *data, t_token *tokens)
{
	char	*clean_cmd;

	if (!args || !args[0])
		return ;
	clean_cmd = remove_quotes_from_arg(args[0]);
	if (!clean_cmd)
		clean_cmd = ft_strdup(args[0]);
	if (!clean_cmd)
		return ;
	execute_builtin_dispatch(args, data, tokens, clean_cmd);
	free(clean_cmd);
}
