/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:43:40 by paboute           #+#    #+#             */
/*   Updated: 2025/04/28 17:30:47 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_flag_echo(char **ptr, int *no_newline)
{
	char	*flag_start;

	if (**ptr == '-')
	{
		(*ptr)++;
		flag_start = *ptr;
		while (**ptr && (**ptr == 'n' || **ptr == 'e'))
			(*ptr)++;
		if (**ptr == '\0' || ft_isspace(**ptr))
			if (ft_strchr(flag_start, 'n'))
				*no_newline = 1;
		if (**ptr && !ft_isspace(**ptr))
			*ptr = flag_start - 1;
		if (*no_newline)
			while (**ptr && ft_isspace(**ptr))
				(*ptr)++;
	}
}

void	handle_no_variable(char **ptr)
{
	ft_putchar_fd('$', 1);
	(*ptr)++;
}

void	handle_exit_status_echo(char **ptr)
{
	ft_putnbr_fd(g_exit_status, 1);
	*ptr += 2;
}

void	print_variable_value(char *var_name, t_data *data, int len)
{
	int	i;

	i = 0;
	while (data->env[i])
	{
		if (ft_strncmp(data->env[i], var_name, len) == 0
			&& data->env[i][len] == '=')
		{
			ft_putstr_fd(data->env[i] + len + 1, 1);
			break ;
		}
		i++;
	}
}

void	process_variable_echo(char *ptr, t_data *data)
{
	char	var_name[256];
	int		i;
	int		j;

	ft_bzero(var_name, 256);
	i = 0;
	j = 1;
	while (ptr[j] && (ft_isalnum(ptr[j]) || ptr[j] == '_'))
	{
		var_name[i] = ptr[j];
		i++;
		j++;
	}
	var_name[i] = '\0';
	print_variable_value(var_name, data, i);
}
