/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:09:51 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 13:14:25 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	process_operator(const char *line, t_token_state *s)
{
	int		type;
	char	*val;
	int		ok;

	type = is_operator(&line[*s->i]);
	if (!type)
		return (1);
	val = get_operator_value(line, s->i, type);
	if (!val)
		return (0);
	ok = create_and_add_token(s, val, type);
	free(val);
	return (ok);
}

int	process_word(const char *line, t_token_state *s)
{
	char	*val;
	int		type;
	int		ok;

	val = get_word_value(line, s->i);
	if (!val)
		return (0);
	type = determine_token_type(s);
	ok = create_and_add_token(s, val, type);
	free(val);
	return (ok);
}

int	process_heredoc(t_token_state *s)
{
	if (!create_and_add_token(s, "<<", HEREDOC))
		return (0);
	*s->i += 2;
	*s->heredoc_next = 1;
	return (1);
}

int	process_heredoc_arg(const char *line, t_token_state *s)
{
	char	*word;
	int		ok;

	word = get_word(line, s->i);
	if (!word)
		return (0);
	ok = create_and_add_token(s, word, ARG);
	free(word);
	if (ok)
		*s->heredoc_next = 0;
	return (ok);
}
