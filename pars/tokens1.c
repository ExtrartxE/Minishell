/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:09:49 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 14:59:40 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_quotes_loop(const char *line, int *i,
	int *in_quotes, char *quote_type)
{
	if (!*in_quotes)
	{
		*in_quotes = 1;
		*quote_type = line[*i];
	}
	else
		*in_quotes = 0;
	(*i)++;
}

int	word_len_loop(const char *line, int *i, int *len)
{
	int		in_quotes;
	char	quote_type;

	in_quotes = 0;
	quote_type = 0;
	while (line[*i] && (!ft_isspace(line[*i]) || in_quotes)
		&& !(!in_quotes && is_operator(&line[*i])))
	{
		if (should_skip_char(line[*i], in_quotes, quote_type))
		{
			handle_quotes_loop(line, i, &in_quotes, &quote_type);
			continue ;
		}
		(*len)++;
		(*i)++;
	}
	return (*len);
}

int	calculate_word_length(const char *line, int start, int *end)
{
	int	len;
	int	i;

	len = 0;
	i = start;
	*end = i;
	len = word_len_loop(line, &i, &len);
	*end = i;
	return (len);
}

void	copy_word_loop(const char *line, int start, int end, char *result)
{
	int		in_quotes;
	char	quote_type;
	int		i;
	int		j;

	i = start;
	j = 0;
	in_quotes = 0;
	quote_type = 0;
	while (i < end)
	{
		if (should_skip_char(line[i], in_quotes, quote_type))
		{
			handle_quotes_loop(line, &i, &in_quotes, &quote_type);
			continue ;
		}
		result[j++] = line[i++];
	}
	result[j] = '\0';
}
