/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 17:27:34 by paboute           #+#    #+#             */
/*   Updated: 2025/04/27 19:47:05 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*create_token(const char *value, int type)
{
	t_token	*new;

	if (!value)
		return (NULL);
	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->value = ft_strdup(value);
	if (!new->value)
	{
		free(new);
		return (NULL);
	}
	new->type = type;
	new->next = NULL;
	return (new);
}

int	join_token(t_token **head, t_token **current, const char *value, int type)
{
	t_token	*new;

	new = create_token(value, type);
	if (!new)
	{
		free_tokens(head);
		return (0);
	}
	if (!*head)
		*head = new;
	else
		(*current)->next = new;
	*current = new;
	return (1);
}

int	is_operator(const char *str)
{
	if (ft_strncmp(str, "<<", 2) == 0)
		return (HEREDOC);
	if (ft_strncmp(str, ">>", 2) == 0)
		return (JOIN);
	if (ft_strncmp(str, "<", 1) == 0)
		return (INPUT);
	if (ft_strncmp(str, ">", 1) == 0)
		return (TRUNC);
	if (ft_strncmp(str, "|", 1) == 0)
		return (PIPE);
	return (0);
}

void	skip_whitespace(const char *str, int *i)
{
	while (str[*i] == ' ' || str[*i] == '\t')
		(*i)++;
}

int	should_skip_char(char c, int in_quotes, char quote_type)
{
	return ((c == quote_type && in_quotes)
		|| ((c == '\'' || c == '"') && !in_quotes));
}
