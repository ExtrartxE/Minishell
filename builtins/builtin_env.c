/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:17:25 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/25 16:15:42 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_all_env(char **env)
{
	int	i;

	i = 0;
	while (env[i] != NULL)
	{
		if (ft_strchr(env[i], '='))
			ft_printf("%s\n", env[i]);
		i++;
	}
}

void	execute_env(char **args, char **env)
{
	int	i;

	if (args[1] == NULL)
		print_all_env(env);
	else
	{
		i = 0;
		find_env_vars(args, env, i);
	}
}

void	find_env_vars(char **args, char **env, int i)
{
	int	found;
	int	j;

	while (args[i + 1] != NULL)
	{
		found = 0;
		j = 0;
		while (env[j] != NULL)
		{
			if (ft_strchr(env[j], '=') && ft_strncmp(env[j], args[i + 1],
					ft_strlen(args[i + 1])) == 0)
			{
				ft_printf("%s\n", env[j]);
				found = 1;
				break ;
			}
			j++;
		}
		if (!found)
			ft_printf("env: %s not found\n", args[i + 1]);
		i++;
	}
}
