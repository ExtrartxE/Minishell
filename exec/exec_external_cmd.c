/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external_cmd.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:33:17 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 12:21:55 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_command_not_found(char **args, char *exec_path, int *redir_fds)
{
	int	i;

	if (exec_path)
		free(exec_path);
	if (ft_strncmp(args[0], "$?", 2) == 0)
		ft_printf("minishell: %d: command not found\n", g_exit_status);
	else
		ft_printf("minishell: %s: command not found\n", args[0]);
	i = 0;
	while (args[i])
		free(args[i++]);
	free(args);
	if (redir_fds[0] != -1)
		close(redir_fds[0]);
	if (redir_fds[1] != -1)
		close(redir_fds[1]);
	if (redir_fds[2] != -1)
		close(redir_fds[2]);
	g_exit_status = 127;
}

void	expand_args_variables(char **args, char **env)
{
	int		i;
	char	*expanded;

	if (!args || !*args)
		return ;
	i = 0;
	while (args[i])
	{
		if (ft_strchr(args[i], '$'))
		{
			expanded = replace_exit_status(args[i]);
			if (expanded)
			{
				free(args[i]);
				args[i] = expanded;
			}
			expanded = expand_env_variables(args[i], env);
			if (expanded)
			{
				free(args[i]);
				args[i] = expanded;
			}
		}
		i++;
	}
}

void	process_single_arg(char **arg, char **env)
{
	char	*expanded;

	if (ft_strchr(*arg, '$'))
	{
		expanded = replace_exit_status(*arg);
		if (expanded)
		{
			free(*arg);
			*arg = expanded;
		}
		expanded = expand_env_variables(*arg, env);
		if (expanded)
		{
			free(*arg);
			*arg = expanded;
		}
	}
	expanded = remove_quotes_from_arg(*arg);
	if (expanded)
	{
		free(*arg);
		*arg = expanded;
	}
}

void	prepare_command_args(char **args, char **env)
{
	int	i;

	if (!args)
		return ;
	i = 0;
	while (args[i])
	{
		process_single_arg(&args[i], env);
		i++;
	}
}
