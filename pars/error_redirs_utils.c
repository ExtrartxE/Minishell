/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_redirs_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:38:16 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 12:41:13 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_redirection_char(char c)
{
	return (c == '>' || c == '<');
}

int	check_heredoc_syntax(const char *line, int *i)
{
	while (line[*i])
	{
		if (line[*i] == '<' && line[*i + 1] == '<')
		{
			*i += 2;
			while (is_space(line[*i]))
				(*i)++;
			if (!line[*i] || line[*i] == '|' || line[*i] == '>'
				|| line[*i] == '<' || line[*i] == ';')
				return (0);
			while (line[*i] && !is_space(line[*i]) && line[*i] != '|'
				&& line[*i] != '>' && line[*i] != '<' && line[*i] != ';')
				(*i)++;
		}
		else
			(*i)++;
	}
	return (1);
}

int	check_redir_token(const char *line, int j)
{
	if (line[j] == '|')
		return (print_syntax_error("|"));
	else if (!line[j])
		return (print_syntax_error("newline"));
	else
		return (print_syntax_error(get_unexpected_token(line, j)));
}

int	check_valid_redir(const char *line, int i)
{
	int	j;
	int	redir_len;

	j = i;
	redir_len = 1;
	if (line[j + 1] == line[j])
		redir_len = 2;
	j += redir_len;
	while (line[j] && is_space(line[j]))
		j++;
	if (!line[j] || line[j] == '|' || line[j] == '>'
		|| line[j] == '<' || line[j] == ';')
		return (check_redir_token(line, j));
	return (1);
}

int	check_invalid_token(const char *line, int i)
{
	const char	*unexpected;

	if (!line[i])
		unexpected = "newline";
	else
		unexpected = get_unexpected_token(line, i);
	return (print_syntax_error(unexpected));
}
