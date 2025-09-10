/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builting_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 13:22:57 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 09:28:38 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_redirection(t_cmd *cmd, t_token *token, t_token *next)
{
	t_redir	*new;
	char	*clean_file;

	if (!cmd || !token || !next)
		return ;
	new = malloc(sizeof(t_redir));
	if (!new)
		return ;
	clean_file = remove_quotes_from_arg(next->value);
	if (!clean_file)
	{
		free(new);
		return ;
	}
	new->file = clean_file;
	new->type = token->type;
	new->next = cmd->redirs;
	cmd->redirs = new;
}

void	process_quotes(const char *arg, char *result, t_quote_ctx *ctx)
{
	while (arg[ctx->i])
	{
		if ((arg[ctx->i] == '"' || arg[ctx->i] == '\'') && (!ctx->in_quotes
				|| ctx->quote_char == arg[ctx->i]))
		{
			if (!ctx->in_quotes)
			{
				ctx->in_quotes = 1;
				ctx->quote_char = arg[ctx->i];
			}
			else
				ctx->in_quotes = 0;
			ctx->i++;
		}
		else
			result[(ctx->j)++] = arg[(ctx->i)++];
	}
	result[ctx->j] = '\0';
}

char	*remove_quotes_from_arg(const char *arg)
{
	char		*result;
	t_quote_ctx	ctx;

	if (!arg || !*arg)
		return (ft_strdup(""));
	result = malloc(strlen(arg) + 1);
	if (!result)
		return (NULL);
	ctx.i = 0;
	ctx.j = 0;
	ctx.in_quotes = 0;
	ctx.quote_char = 0;
	process_quotes(arg, result, &ctx);
	return (result);
}

char	**realloc_args(char **args, int size)
{
	char	**new_args;
	int		i;

	if (!args)
		return (NULL);
	new_args = malloc((size + 2) * sizeof(char *));
	if (!new_args)
		return (NULL);
	i = 0;
	while (i < size && args[i])
	{
		new_args[i] = args[i];
		i++;
	}
	new_args[i] = NULL;
	new_args[i + 1] = NULL;
	free(args);
	return (new_args);
}

int	add_argument_to_cmd(t_cmd *cmd, char *clean_value)
{
	int		i;
	char	**new_args;

	i = 0;
	while (cmd->args[i])
		i++;
	new_args = realloc_args(cmd->args, i);
	if (!new_args)
	{
		free(clean_value);
		return (0);
	}
	new_args[i] = clean_value;
	cmd->args = new_args;
	return (1);
}
