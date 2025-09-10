/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:24:14 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 09:34:16 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	has_pipe(t_token *tokens)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if (current->type == PIPE)
			return (1);
		current = current->next;
	}
	return (0);
}

void	check_token_is_cmd(t_token *tokens, int *has_cmd)
{
	t_token	*current;

	current = tokens;
	*has_cmd = 0;
	while (current)
	{
		if (current->type == CMD)
			*has_cmd = 1;
		current = current->next;
	}
}

void	find_heredoc_tokens(t_token *tokens, t_token **last_hd)
{
	t_token	*redir;

	*last_hd = NULL;
	redir = tokens;
	while (redir)
	{
		if (redir->type == HEREDOC && redir->next && redir->next->type == ARG)
			*last_hd = redir;
		redir = redir->next;
	}
}

int	check_token_is_redirection(t_token *token)
{
	if (token->type == HEREDOC || token->type == TRUNC || token->type == JOIN
		|| token->type == INPUT)
		return (1);
	return (0);
}
