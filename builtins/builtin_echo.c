/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:13:36 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 16:13:30 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_quotes_echo(char **ptr, int *in_quotes, char *quote_type)
{
	if (!*in_quotes && (**ptr == '\'' || **ptr == '"'))
	{
		*in_quotes = 1;
		*quote_type = **ptr;
		(*ptr)++;
	}
	else if (*in_quotes && **ptr == *quote_type)
	{
		*in_quotes = 0;
		*quote_type = 0;
		(*ptr)++;
	}
	else if (*in_quotes && (**ptr == '\'' || **ptr == '"')
		&& **ptr != *quote_type)
	{
		ft_putchar_fd(**ptr, 1);
		(*ptr)++;
	}
}

void	echo_print_char(char **ptr, int in_quotes, int *next_exists)
{
	char	*p;

	p = *ptr;
	if (*p == ' ' && !in_quotes)
	{
		while (*p == ' ')
			p++;
		if (*p)
			*next_exists = 1;
	}
	else
	{
		ft_putchar_fd(*p, 1);
		p++;
	}
	*ptr = p;
}
