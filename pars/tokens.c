/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:24:07 by paboute           #+#    #+#             */
/*   Updated: 2025/04/27 17:03:34 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_token_state(t_token_state *s, t_token **head, t_init_state *init)
{
	s->head = head;
	s->i = init->i;
	s->heredoc_next = init->heredoc_next;
	s->current = init->current;
	*s->i = 0;
	*s->heredoc_next = 0;
	*s->current = NULL;
}

int	tokenize_loop(const char *line, t_token **head, char **env)
{
	t_token_state	s;
	t_init_state	init;
	int				i;
	int				heredoc_next;
	t_token			*cur;

	(void)env;
	init.i = &i;
	init.heredoc_next = &heredoc_next;
	init.current = &cur;
	init_token_state(&s, head, &init);
	while (line[i])
	{
		skip_whitespace(line, &i);
		if (!line[i])
			break ;
		if (!handle_token_state(line, &s))
		{
			free_tokens(head);
			return (0);
		}
	}
	return (1);
}

int	handle_quotes(char **str)
{
	if (!str || !*str)
		return (0);
	if (((*str)[0] == '\'' || (*str)[0] == '"') && (*str)[ft_strlen(*str)
			- 1] == (*str)[0])
		return (1);
	return (1);
}

int	expand_home(t_token *token)
{
	char	*home;
	char	*exp;

	if (!token || !token->value || token->value[0] != '~')
		return (1);
	home = getenv("HOME");
	if (!home)
		return (1);
	exp = ft_strjoin(home, token->value + 1);
	if (!exp)
		return (0);
	free(token->value);
	token->value = exp;
	return (1);
}

t_token	*tokenize(const char *line, char **env)
{
	t_token	*head;
	t_token	*cur;

	head = NULL;
	if (!check_syntax(line))
		return (NULL);
	if (!tokenize_loop(line, &head, env))
		return (NULL);
	cur = head;
	while (cur)
	{
		if (!handle_quotes(&cur->value))
			return (free_tokens(&head), NULL);
		if (!expand_home(cur))
			return (free_tokens(&head), NULL);
		cur = cur->next;
	}
	return (head);
}
