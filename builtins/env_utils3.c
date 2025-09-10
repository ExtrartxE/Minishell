/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:02:32 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/23 13:02:52 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_env_var_with_equals(t_data *data, char *name, char *value,
	int has_equals)
{
	int		index;
	char	*new_var;

	new_var = prepare_env_var_equals(name, value, has_equals);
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

char	**allocate_new_env(int env_size)
{
	char	**new_env;

	new_env = malloc(sizeof(char *) * env_size);
	if (!new_env)
		return (NULL);
	return (new_env);
}

void	copy_env_except_index(char **src, char **dest, int index, int env_size)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < env_size)
	{
		if (i != index)
		{
			dest[j] = src[i];
			j++;
		}
		else
		{
			free(src[i]);
		}
		i++;
	}
	dest[env_size - 1] = NULL;
}

void	unset_env_var(t_data *data, char *name)
{
	int		index;
	int		env_size;
	char	**new_env;

	index = find_env_var(data->env, name);
	if (index == -1)
		return ;
	env_size = count_env_variables(data->env);
	new_env = allocate_new_env(env_size);
	if (!new_env)
		return ;
	copy_env_except_index(data->env, new_env, index, env_size);
	free(data->env);
	data->env = new_env;
}

void	copy_updated_env(char **src, char **dest, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		dest[i] = src[i];
		i++;
	}
}
