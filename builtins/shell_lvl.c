/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_lvl.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:52:34 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/22 18:04:06 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_in_minishell(char **env)
{
	int	i;
	int	in_minishell;

	i = 0;
	in_minishell = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "MINISHELL=true", 14) == 0)
		{
			in_minishell = 1;
			break ;
		}
		i++;
	}
	return (in_minishell);
}

int	get_shlvl_value(char **env)
{
	int		i;
	int		shlvl;
	char	*env_value;

	i = 0;
	shlvl = 1;
	while (env[i])
	{
		if (ft_strncmp(env[i], "SHLVL=", 6) == 0)
		{
			env_value = env[i] + 6;
			shlvl = ft_atoi(env_value) + 1;
			break ;
		}
		i++;
	}
	return (shlvl);
}

void	update_shlvl(t_data *data, int shlvl)
{
	int		i;
	char	shlvl_str[20];
	char	*num_str;

	ft_strlcpy(shlvl_str, "SHLVL=", 7);
	num_str = ft_itoa(shlvl);
	if (!num_str)
		return ;
	ft_strlcat(shlvl_str, num_str, sizeof(shlvl_str));
	free(num_str);
	i = 0;
	while (data->env[i])
	{
		if (ft_strncmp(data->env[i], "SHLVL=", 6) == 0)
		{
			free(data->env[i]);
			data->env[i] = ft_strdup(shlvl_str);
			break ;
		}
		i++;
	}
}

void	add_env_var(t_data *data, char *var_str)
{
	int		count;
	char	**new_env;
	int		i;

	count = 0;
	while (data->env[count])
		count++;
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
		return ;
	i = 0;
	while (i < count)
	{
		new_env[i] = data->env[i];
		i++;
	}
	new_env[count] = ft_strdup(var_str);
	new_env[count + 1] = NULL;
	free(data->env);
	data->env = new_env;
}
