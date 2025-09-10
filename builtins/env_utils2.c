/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:01:35 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/23 13:09:33 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*prepare_env_var(char *name, char *value)
{
	char	*new_var;
	size_t	name_len;
	size_t	value_len;

	name_len = ft_strlen(name);
	value_len = ft_strlen(value);
	new_var = malloc(name_len + value_len + 2);
	if (!new_var)
		return (NULL);
	ft_strlcpy(new_var, name, name_len + 1);
	new_var[name_len] = '=';
	ft_strlcpy(new_var + name_len + 1, value, value_len + 1);
	return (new_var);
}

void	replace_env_var(t_data *data, char *new_var, int index)
{
	free(data->env[index]);
	data->env[index] = new_var;
}

int	create_new_env(t_data *data, char *new_var)
{
	int		env_size;
	char	**new_env;
	int		i;

	env_size = count_env_variables(data->env);
	new_env = malloc(sizeof(char *) * (env_size + 2));
	if (!new_env)
		return (0);
	i = 0;
	while (i < env_size)
	{
		new_env[i] = data->env[i];
		i++;
	}
	new_env[env_size] = new_var;
	new_env[env_size + 1] = NULL;
	free(data->env);
	data->env = new_env;
	return (1);
}

void	set_env_var(t_data *data, char *name, char *value)
{
	int		index;
	char	*new_var;

	new_var = prepare_env_var(name, value);
	if (!new_var)
		return ;
	index = find_env_var(data->env, name);
	if (index != -1)
	{
		replace_env_var(data, new_var, index);
	}
	else
	{
		if (!create_new_env(data, new_var))
		{
			free(new_var);
		}
	}
}

char	*prepare_env_var_equals(char *name, char *value, int has_equals)
{
	char	*new_var;
	size_t	name_len;
	size_t	value_len;

	name_len = ft_strlen(name);
	value_len = ft_strlen(value);
	if (has_equals)
	{
		new_var = malloc(name_len + value_len + 2);
		if (!new_var)
			return (NULL);
		ft_strlcpy(new_var, name, name_len + 1);
		new_var[name_len] = '=';
		ft_strlcpy(new_var + name_len + 1, value, value_len + 1);
	}
	else
	{
		new_var = ft_strdup(name);
	}
	return (new_var);
}
