/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_lvl2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:53:06 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/22 17:53:08 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_shlvl_if_missing(t_data *data, int shlvl)
{
	char	shlvl_str[20];
	char	*num_str;

	ft_strlcpy(shlvl_str, "SHLVL=", 7);
	num_str = ft_itoa(shlvl);
	if (!num_str)
		return ;
	ft_strlcat(shlvl_str, num_str, sizeof(shlvl_str));
	free(num_str);
	add_env_var(data, shlvl_str);
}

void	add_minishell_var(t_data *data)
{
	int	i;

	i = 0;
	while (data->env[i])
	{
		if (ft_strncmp(data->env[i], "MINISHELL=", 10) == 0)
		{
			free(data->env[i]);
			data->env[i] = ft_strdup("MINISHELL=true");
			return ;
		}
		i++;
	}
	add_env_var(data, "MINISHELL=true");
}

void	handle_shell_level(t_data *data)
{
	int		shlvl;
	int		in_minishell;
	int		i;

	in_minishell = check_in_minishell(data->env);
	if (in_minishell)
		shlvl = get_shlvl_value(data->env);
	else
		shlvl = 1;
	i = 0;
	while (data->env[i])
	{
		if (ft_strncmp(data->env[i], "SHLVL=", 6) == 0)
		{
			update_shlvl(data, shlvl);
			break ;
		}
		i++;
	}
	if (!data->env[i])
		add_shlvl_if_missing(data, shlvl);
	add_minishell_var(data);
}
