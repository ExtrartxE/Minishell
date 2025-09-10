/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/30 16:26:40 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 12:55:12 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_redir_syntax_at_pos(const char *line, int i)
{
	char	c;
	int		redir_len;

	c = line[i];
	if (c != '>' && c != '<')
		return (1);
	if ((c == '<' && line[i + 1] == '>')
		|| (c == '>' && line[i + 1] == '<'))
		return (print_syntax_error(get_unexpected_token(line, i)));
	redir_len = 1;
	if (line[i + 1] == c)
		redir_len = 2;
	i += redir_len;
	while (line[i] && is_space(line[i]))
		i++;
	if (!line[i])
		return (print_syntax_error("newline"));
	if (line[i] == '|' || line[i] == '>' || line[i] == '<' || line[i] == ';')
		return (print_syntax_error(get_unexpected_token(line, i)));
	return (1);
}

int	check_redir_syntax(const char *line, int *i)
{
	int	j;
	int	ok;

	j = *i;
	ok = check_redir_syntax_at_pos(line, j);
	if (ok)
	{
		*i = j;
		return (1);
	}
	return (0);
}

static int	check_syntax_element(const char *line, int *i)
{
	if (!check_pipe_syntax(line, i))
		return (0);
	if (!check_redir_syntax(line, i))
		return (0);
	return (1);
}

static int	check_syntax_quotes_and_elements(const char *line)
{
	int		i;
	int		in_quotes;
	char	quote_type;

	i = 0;
	in_quotes = 0;
	quote_type = 0;
	while (line[i])
	{
		if (!in_quotes && (line[i] == '\'' || line[i] == '"'))
		{
			in_quotes = 1;
			quote_type = line[i];
		}
		else if (in_quotes && line[i] == quote_type)
			in_quotes = 0;
		if (!in_quotes)
			if (!check_syntax_element(line, &i))
				return (0);
		if (line[i])
			i++;
	}
	return (1);
}

int	check_syntax(const char *line)
{
	if (!line || !*line)
		return (0);
	if (!check_unclosed_quotes(line))
		return (0);
	if (!check_syntax_quotes_and_elements(line))
		return (0);
	return (1);
}
