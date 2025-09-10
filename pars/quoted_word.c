/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quoted_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 13:32:18 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 14:00:43 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_quoted_word(const char *line, int *i, char quote)
{
	int		start;
	char	*word;

	start = *i;
	(*i)++;
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (!line[*i])
		return (NULL);
	word = ft_substr(line, start, *i - start + 1);
	(*i)++;
	return (word);
}

static void	update_quote_state(char c, int *in_quotes, char *quote_type)
{
	if ((c == '"' || c == '\'') && !*in_quotes)
	{
		*in_quotes = 1;
		*quote_type = c;
	}
	else if (c == *quote_type && *in_quotes)
		*in_quotes = 0;
}

char	*get_word(const char *line, int *i)
{
	int		start;
	int		in_quotes;
	char	quote_type;

	in_quotes = 0;
	quote_type = 0;
	start = *i;
	while (line[*i])
	{
		if (!in_quotes && ft_strchr(" <>|", line[*i]))
			break ;
		update_quote_state(line[*i], &in_quotes, &quote_type);
		(*i)++;
	}
	return (ft_substr(line, start, *i - start));
}
