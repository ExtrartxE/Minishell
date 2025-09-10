/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_get_word.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:44:23 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 14:00:20 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_quote_state(char c, int *in_quotes, char *quote_type)
{
	if (!*in_quotes)
		*quote_type = 0;
	if ((c == '\'' || c == '"') && (!*in_quotes || c == *quote_type))
	{
		*in_quotes = !*in_quotes;
		if (*in_quotes)
			*quote_type = c;
		else
			*quote_type = 0;
	}
}

int	get_word_end(const char *line, int start)
{
	int		end;
	int		in_quotes;
	char	quote_type;

	end = start;
	in_quotes = 0;
	quote_type = 0;
	while (line[end] && (in_quotes || (!ft_isspace(line[end])
				&& !is_operator(&line[end]))))
	{
		update_quote_state(line[end], &in_quotes, &quote_type);
		end++;
	}
	return (end);
}

char	*get_word_value(const char *line, int *i)
{
	int		start;
	int		end;
	int		len;
	char	*res;

	start = *i;
	end = get_word_end(line, start);
	len = end - start;
	res = ft_substr(line, start, len);
	*i = end;
	return (res);
}
