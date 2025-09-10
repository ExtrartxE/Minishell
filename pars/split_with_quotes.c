/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_with_quotes.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 00:14:40 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 11:50:01 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_in_quote(char c, char *current_quote)
{
	if (*current_quote == 0 && (c == '\'' || c == '"'))
	{
		*current_quote = c;
		return (1);
	}
	else if (*current_quote == c)
	{
		*current_quote = 0;
		return (1);
	}
	return (*current_quote != 0);
}

static int	count_words(char const *s, char c)
{
	int		count;
	char	current_quote;
	int		i;

	count = 0;
	current_quote = 0;
	i = 0;
	while (s[i] != '\0')
	{
		while (s[i] != '\0' && s[i] == c && !is_in_quote(s[i], &current_quote))
			i++;
		if (s[i] != '\0')
			count++;
		while (s[i] != '\0' && (s[i] != c || is_in_quote(s[i],
					&current_quote)))
			i++;
	}
	return (count);
}

static char	*ft_strndup(char const *start, char const *end)
{
	char	*word;
	size_t	len;
	size_t	i;

	len = end - start;
	word = (char *)malloc((len + 1) * sizeof(char));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = start[i];
		i++;
	}
	word[len] = '\0';
	return (word);
}

static char	*get_word_split(char const **s, char c, char *current_quote)
{
	char const	*start;
	char const	*end;

	while (**s && (**s == c) && !is_in_quote(**s, current_quote))
		(*s)++;
	start = *s;
	while (**s && (**s != c || is_in_quote(**s, current_quote)))
		(*s)++;
	end = *s;
	return (ft_strndup(start, end));
}

char	**ft_split_with_quotes(char const *s, char c)
{
	char	**tab;
	int		word_count;
	int		word_index;
	char	current_quote;

	if (!s)
		return (NULL);
	current_quote = 0;
	word_count = count_words(s, c);
	tab = (char **)malloc((word_count + 1) * sizeof(char *));
	if (!tab)
		return (NULL);
	word_index = 0;
	while (*s && word_index < word_count)
	{
		tab[word_index] = get_word_split(&s, c, &current_quote);
		if (!tab[word_index])
			return (free_tab(tab, word_index));
		word_index++;
	}
	tab[word_index] = NULL;
	return (tab);
}
