/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:50:25 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/22 18:02:53 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	export_no_args(t_data *data)
{
	char	**sorted_env;
	int		env_size;

	env_size = 0;
	while (data->env[env_size])
		env_size++;
	sorted_env = malloc(sizeof(char *) * (env_size + 1));
	if (!sorted_env)
		return ;
	copy_env_to_sorted(data->env, sorted_env, env_size);
	sort_env_array(sorted_env, env_size);
	print_exported_vars(sorted_env, env_size);
	free_sorted_env(sorted_env, env_size);
}

void	copy_env_to_sorted(char **env, char **sorted_env, int env_size)
{
	int	i;

	i = 0;
	while (i < env_size)
	{
		sorted_env[i] = ft_strdup(env[i]);
		i++;
	}
	sorted_env[env_size] = NULL;
}

void	sort_env_array(char **sorted_env, int env_size)
{
	int		i;
	int		j;
	char	*temp;

	i = 0;
	while (i < env_size - 1)
	{
		j = 0;
		while (j < env_size - i - 1)
		{
			if (compare_env_names(sorted_env[j], sorted_env[j + 1]) > 0)
			{
				temp = sorted_env[j];
				sorted_env[j] = sorted_env[j + 1];
				sorted_env[j + 1] = temp;
			}
			j++;
		}
		i++;
	}
}

int	compare_env_names(char *var1, char *var2)
{
	char	*name1;
	char	*name2;
	int		result;
	char	*equals1;
	char	*equals2;

	name1 = ft_strdup(var1);
	equals1 = ft_strchr(name1, '=');
	if (equals1)
		*equals1 = '\0';
	name2 = ft_strdup(var2);
	equals2 = ft_strchr(name2, '=');
	if (equals2)
		*equals2 = '\0';
	result = ft_strncmp(name1, name2, ft_strlen(name1) + 1);
	free(name1);
	free(name2);
	return (result);
}

void	print_exported_vars(char **sorted_env, int env_size)
{
	int		i;
	char	*var;
	char	*equals;

	i = 0;
	while (i < env_size)
	{
		var = sorted_env[i];
		equals = ft_strchr(var, '=');
		if (equals)
		{
			*equals = '\0';
			ft_printf("declare -x %s=\"%s\"\n", var, equals + 1);
			*equals = '=';
		}
		else
		{
			ft_printf("declare -x %s\n", var);
		}
		i++;
	}
}
