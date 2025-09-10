/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:04:37 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 11:53:34 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_path_from_env(char **env)
{
	char	*path_env;
	int		i;

	i = 0;
	path_env = NULL;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			path_env = ft_strdup(env[i] + 5);
			break ;
		}
		i++;
	}
	return (path_env);
}

char	*try_direct_path(char *cmd)
{
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	return (NULL);
}

char	*build_cmd_path(char *token, char *cmd)
{
	char	*full_path;
	int		token_len;
	int		cmd_len;

	token_len = ft_strlen(token);
	cmd_len = ft_strlen(cmd);
	full_path = malloc(token_len + cmd_len + 2);
	if (!full_path)
		return (NULL);
	ft_strlcpy(full_path, token, token_len + 1);
	ft_strlcat(full_path, "/", token_len + 2);
	ft_strlcat(full_path, cmd, token_len + cmd_len + 2);
	return (full_path);
}

char	*try_path_token(char *token, char *cmd, char *path_env)
{
	char	*full_path;

	full_path = build_cmd_path(token, cmd);
	if (!full_path)
	{
		free(path_env);
		return (NULL);
	}
	if (access(full_path, X_OK) == 0)
	{
		free(path_env);
		return (full_path);
	}
	free(full_path);
	return (NULL);
}

char	*find_executable(char *cmd, char **env)
{
	char	*path_env;
	char	*path;
	char	*token;
	char	*result;

	result = try_direct_path(cmd);
	if (result)
		return (result);
	path_env = get_path_from_env(env);
	if (!path_env)
		return (NULL);
	path = path_env;
	token = ft_strtok(&path, ":");
	while (token)
	{
		result = try_path_token(token, cmd, path_env);
		if (result)
			return (result);
		token = ft_strtok(&path, ":");
	}
	free(path_env);
	return (NULL);
}
