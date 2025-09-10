/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo5.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:27:14 by paboute           #+#    #+#             */
/*   Updated: 2025/04/28 17:32:17 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	process_in_quotes(char **ptr)
{
	ft_putchar_fd(**ptr, 1);
	(*ptr)++;
}

void	skip_spaces_outside_quotes(char **ptr, int *next_exists)
{
	skip_spaces(ptr);
	if (**ptr)
		*next_exists = 1;
}

void	process_char_echo(char **ptr, int *in_quotes, char *quote_type,
		int *next_exists)
{
	(void)quote_type;
	if (**ptr == ' ')
	{
		if (*in_quotes)
			process_in_quotes(ptr);
		else
			skip_spaces_outside_quotes(ptr, next_exists);
	}
	else
	{
		ft_putchar_fd(**ptr, 1);
		(*ptr)++;
	}
}

void	skip_command_echo(char **ptr)
{
	while (**ptr && !ft_isspace(**ptr))
		(*ptr)++;
	while (**ptr && ft_isspace(**ptr))
		(*ptr)++;
}

void	handle_char_echo(char **ptr, t_data *data, int *in_quotes,
		char *quote_type)
{
	int	next_exists;

	(void)data;
	next_exists = 0;
	process_char_echo(ptr, in_quotes, quote_type, &next_exists);
	if (next_exists)
		ft_putchar_fd(' ', 1);
}
