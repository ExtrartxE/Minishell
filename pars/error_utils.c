/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 12:20:00 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 17:36:01 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r');
}

static const char	*get_redir_token(const char *line, int i)
{
	if (line[i + 1] == line[i])
	{
		if (line[i] == '>')
			return (">>");
		return ("<<");
	}
	if (line[i] == '>')
		return (">");
	return ("<");
}

const char	*get_unexpected_token(const char *line, int i)
{
	if (line[i] == '>' || line[i] == '<')
		return (get_redir_token(line, i));
	if (line[i] == '|')
		return ("|");
	if (line[i] == ';')
		return (";");
	if (!line[i])
		return ("newline");
	return ("newline");
}

static int	check_pipe_syntax_at_pos(const char *line, int i)
{
	if (line[i] != '|')
		return (1);
	if (i == 0)
		return (print_syntax_error("|"));
	i++;
	while (line[i] && is_space(line[i]))
		i++;
	if (!line[i])
		return (print_syntax_error("newline"));
	if (line[i] == '|' || line[i] == ';')
		return (print_syntax_error("|"));
	return (1);
}

int	check_pipe_syntax(const char *line, int *i)
{
	int	j;
	int	ok;

	j = *i;
	ok = check_pipe_syntax_at_pos(line, j);
	if (ok)
	{
		*i = j;
		return (1);
	}
	return (0);
}
