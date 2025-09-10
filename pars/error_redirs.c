/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_redirs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 13:20:05 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 12:41:06 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_left_greater(const char *line, int *i)
{
	*i += 2;
	while (is_space(line[*i]))
		(*i)++;
	if (!line[*i] || line[*i] == '|' || line[*i] == '>' || line[*i] == '<'
		|| line[*i] == ';')
		return (check_invalid_token(line, *i));
	return (1);
}

int	check_redirections(const char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '<' && line[i + 1] == '>')
		{
			if (!handle_left_greater(line, &i))
				return (0);
			continue ;
		}
		if (line[i] == '>' || line[i] == '<')
		{
			if (!check_valid_redir(line, i))
				return (0);
		}
		i++;
	}
	return (1);
}

static void	update_quote_state(const char c, int *in_quotes, char *quote_type)
{
	if ((c == '\'' || c == '"') && !*in_quotes)
	{
		*quote_type = c;
		*in_quotes = 1;
	}
	else if (c == *quote_type && *in_quotes)
		*in_quotes = 0;
}

int	check_consecutive_redirs(const char *line)
{
	int		i;
	int		in_quotes;
	char	quote_type;

	i = 0;
	in_quotes = 0;
	while (line[i])
	{
		update_quote_state(line[i], &in_quotes, &quote_type);
		if (!in_quotes && is_redirection_char(line[i]))
		{
			if (line[i] == '<' && line[i + 1] == '>')
			{
				i += 2;
				continue ;
			}
			if (!check_valid_redir(line, i))
				return (0);
		}
		i++;
	}
	return (1);
}

int	check_redir_validity(const char *line, int *i)
{
	int	start;

	start = *i;
	*i += ft_strlen(get_unexpected_token(line, *i));
	while (is_space(line[*i]))
		(*i)++;
	if (!line[*i] || line[*i] == '|' || line[*i] == '>'
		|| line[*i] == '<' || line[*i] == ';')
	{
		*i = start;
		return (0);
	}
	return (1);
}
