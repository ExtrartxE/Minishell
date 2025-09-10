/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 13:09:46 by paboute           #+#    #+#             */
/*   Updated: 2025/04/28 15:11:39 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	determine_token_type(t_token_state *s)
{
	if (!*s->head)
		return (CMD);
	if ((*s->current)->type == PIPE)
		return (CMD);
	return (ARG);
}

char	*get_operator_value(const char *line, int *i, int op_type)
{
	int		len;
	char	*val;

	len = 1;
	if (op_type == HEREDOC || op_type == JOIN)
		len = 2;
	val = ft_substr(line, *i, len);
	if (!val)
		return (NULL);
	*i += len;
	return (val);
}

int	create_and_add_token(t_token_state *s, char *val, int type)
{
	t_token	*new;

	new = create_token(val, type);
	if (!new)
		return (0);
	if (!*s->head)
		*s->head = new;
	else
		(*s->current)->next = new;
	*s->current = new;
	return (1);
}

int	handle_token_state(const char *line, t_token_state *s)
{
	if (ft_strncmp(&line[*s->i], "<<", 2) == 0)
		return (process_heredoc(s));
	if (*s->heredoc_next)
		return (process_heredoc_arg(line, s));
	if (line[*s->i] == '|' || line[*s->i] == '<' || line[*s->i] == '>')
		return (process_operator(line, s));
	return (process_word(line, s));
}

int	is_in_single_quotes(const char *str)
{
	int	i;
	int	in_single;
	int	in_double;

	i = 0;
	in_single = 0;
	in_double = 0;
	while (str && str[i])
	{
		if (str[i] == '\'' && !in_double)
			in_single = !in_single;
		else if (str[i] == '"' && !in_single)
			in_double = !in_double;
		if (str[i] == '$' && in_single)
			return (1);
		i++;
	}
	return (0);
}
