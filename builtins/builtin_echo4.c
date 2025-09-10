/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo4.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:27:12 by paboute           #+#    #+#             */
/*   Updated: 2025/04/28 17:31:35 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_dollar_cases(char **ptr, t_data *data, char quote_type,
		int in_quotes)
{
	if (!(*ptr)[1] || ft_isspace((*ptr)[1]) || (*ptr)[1] == '>'
		|| (*ptr)[1] == '|' || (quote_type == '\'' && in_quotes)
			|| (!ft_isalpha((*ptr)[1]) && (*ptr)[1] != '_' && (*ptr)[1] != '?'))
	{
		handle_no_variable(ptr);
		return ;
	}
	if ((*ptr)[1] == '?')
	{
		handle_exit_status_echo(ptr);
		return ;
	}
	process_variable_echo(*ptr, data);
	(*ptr)++;
	while (**ptr && (ft_isalnum(**ptr) || **ptr == '_'))
		(*ptr)++;
}

void	get_var_name_echo(char *dst, char *src)
{
	int	i;
	int	j;

	i = 0;
	j = 1;
	while (src[j] && (ft_isalnum(src[j]) || src[j] == '_'))
	{
		dst[i] = src[j];
		i++;
		j++;
	}
	dst[i] = '\0';
}

void	handle_env_var_echo(char **ptr, t_data *data)
{
	char	var_name[256];
	int		env_idx;

	ft_bzero(var_name, 256);
	get_var_name_echo(var_name, *ptr);
	env_idx = 0;
	while (data->env[env_idx])
	{
		if (ft_strncmp(data->env[env_idx], var_name, ft_strlen(var_name)) == 0
			&& data->env[env_idx][ft_strlen(var_name)] == '=')
		{
			ft_putstr_fd(data->env[env_idx] + ft_strlen(var_name) + 1, 1);
			break ;
		}
		env_idx++;
	}
	*ptr += ft_strlen(var_name) + 1;
}

void	handle_dollar_echo(char **ptr, t_data *data, char quote_type,
		int in_quotes)
{
	if (in_quotes && quote_type == '\'')
	{
		handle_no_variable(ptr);
		return ;
	}
	if ((*ptr)[1] == '?')
	{
		handle_exit_status_echo(ptr);
		return ;
	}
	if (ft_isalpha((*ptr)[1]) || (*ptr)[1] == '_')
		handle_env_var_echo(ptr, data);
	else
		handle_no_variable(ptr);
}

void	skip_spaces(char **ptr)
{
	while (**ptr == ' ')
		(*ptr)++;
}
