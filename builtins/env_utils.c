/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:00:43 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 17:25:41 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_env_variables(char **env)
{
	int	count;

	count = 0;
	while (env[count])
		count++;
	return (count);
}

char	**duplicate_env(char **env)
{
	char	**new_env;
	int		i;
	int		count;

	count = count_env_variables(env);
	new_env = malloc(sizeof(char *) * (count + 1));
	if (!new_env)
		return (NULL);
	i = 0;
	while (i < count)
	{
		new_env[i] = ft_strdup(env[i]);
		if (!new_env[i])
		{
			free_env_partial(new_env, i);
			return (NULL);
		}
		i++;
	}
	new_env[count] = NULL;
	return (new_env);
}

void	free_env_partial(char **env, int index)
{
	int	i;

	i = 0;
	while (i < index)
	{
		free(env[i]);
		i++;
	}
	free(env);
}

int	check_env_name_match(char *env_var, char *name, size_t name_len)
{
	char	*eq_pos;

	eq_pos = ft_strchr(env_var, '=');
	if (eq_pos)
	{
		if ((size_t)(eq_pos - env_var) == name_len)
		{
			if (ft_strncmp(env_var, name, name_len) == 0)
				return (1);
		}
	}
	else if (ft_strlen(env_var) == name_len
		&& ft_strncmp(env_var, name, name_len) == 0)
		return (1);
	return (0);
}

int	find_env_var(char **env, char *name)
{
	int		i;
	size_t	name_len;

	i = 0;
	name_len = ft_strlen(name);
	while (env[i])
	{
		if (check_env_name_match(env[i], name, name_len))
			return (i);
		i++;
	}
	return (-1);
}
