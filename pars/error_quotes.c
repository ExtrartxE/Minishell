/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 13:20:07 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 12:55:24 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_quotes(const char *line)
{
	int		i;
	char	quote;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\'' || line[i] == '"')
		{
			quote = line[i++];
			while (line[i] && line[i] != quote)
				i++;
			if (!line[i])
				return (0);
		}
		i++;
	}
	return (1);
}

int	check_unclosed_quotes(const char *line)
{
	int		in_quote;
	char	quote_type;
	int		i;

	in_quote = 0;
	quote_type = 0;
	i = 0;
	while (line[i])
	{
		if ((line[i] == '\'' || line[i] == '"') && !in_quote)
		{
			in_quote = 1;
			quote_type = line[i];
		}
		else if (line[i] == quote_type && in_quote)
			in_quote = 0;
		i++;
	}
	if (in_quote)
	{
		ft_putstr_fd("minishell: syntax error: unexpected end of file\n", 2);
		g_exit_status = 2;
		return (0);
	}
	return (1);
}
