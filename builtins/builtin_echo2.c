/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 17:40:01 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 17:26:09 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_echo_loop(char *ptr, t_data *data, int no_newline)
{
	int		in_quotes;
	char	quote_type;

	in_quotes = 0;
	quote_type = 0;
	while (*ptr)
	{
		if (*ptr == '\'' || *ptr == '"')
		{
			handle_quotes_echo(&ptr, &in_quotes, &quote_type);
			continue ;
		}
		if (*ptr == '$' && (!in_quotes || quote_type == '"'))
		{
			handle_dollar_echo(&ptr, data, quote_type, in_quotes);
			continue ;
		}
		handle_char_echo(&ptr, data, &in_quotes, &quote_type);
	}
	if (!no_newline)
		ft_putchar_fd('\n', 1);
}

void	handle_quoted_section(char **ptr, t_data *data, char quote_char)
{
	(*ptr)++;
	while (**ptr && **ptr != quote_char)
	{
		if (**ptr == '$' && quote_char == '"')
			handle_dollar_echo(ptr, data, quote_char, 1);
		else
		{
			ft_putchar_fd(**ptr, 1);
			(*ptr)++;
		}
	}
	if (**ptr)
		(*ptr)++;
}

static int	is_valid_flag(char *flag_ptr)
{
	while (*flag_ptr && *flag_ptr != ' ')
	{
		if (*flag_ptr != 'n')
			return (0);
		flag_ptr++;
	}
	return (1);
}

static void	skip_flag_n(char **ptr)
{
	(*ptr)++;
	while (**ptr && **ptr == 'n')
		(*ptr)++;
	while (**ptr && ft_isspace(**ptr))
		(*ptr)++;
}

void	execute_echo(char *command, t_data *data)
{
	char	*ptr;
	int		no_newline;

	ptr = command;
	no_newline = 0;
	skip_command_echo(&ptr);
	if (*ptr == '-')
	{
		if (is_valid_flag(ptr + 1))
		{
			no_newline = 1;
			skip_flag_n(&ptr);
		}
	}
	execute_echo_loop(ptr, data, no_newline);
	g_exit_status = 0;
}
