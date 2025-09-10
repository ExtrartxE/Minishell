/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_expansion.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:33:38 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 11:43:57 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	collect_var_name(char *line, int *i, char *var_name)
{
	int	var_start;
	int	var_end;
	int	var_len;

	var_start = *i + 1;
	var_end = var_start;
	while (line[var_end] && (ft_isalnum(line[var_end]) || line[var_end] == '_'))
		var_end++;
	var_len = var_end - var_start;
	ft_strlcpy(var_name, line + var_start, var_len + 1);
	*i = var_end;
}

static void	init_context(t_expansion_context *ctx, char *line, char **env)
{
	ctx->result = malloc(ft_strlen(line) * 4);
	if (!ctx->result)
		return ;
	ctx->line = line;
	ctx->env = env;
	ctx->i = 0;
	ctx->j = 0;
	ctx->in_quotes = 0;
	ctx->quote_type = 0;
}

static void	handle_quotes_setup(t_expansion_context *ctx)
{
	int	is_quote_start;
	int	is_quote_end;

	is_quote_start = ((ctx->line[ctx->i] == '\'' || ctx->line[ctx->i] == '"')
			&& !ctx->in_quotes);
	is_quote_end = (ctx->line[ctx->i] == ctx->quote_type && ctx->in_quotes);
	if (is_quote_start)
	{
		ctx->quote_type = ctx->line[ctx->i];
		ctx->in_quotes = 1;
		ctx->result[ctx->j++] = ctx->line[ctx->i++];
	}
	else if (is_quote_end)
	{
		ctx->in_quotes = 0;
		ctx->quote_type = 0;
		ctx->result[ctx->j++] = ctx->line[ctx->i++];
	}
}

static void	handle_variable_cases(t_expansion_context *ctx)
{
	int		is_valid_var_start;
	char	var_name[256];

	is_valid_var_start = (ft_isalpha(ctx->line[ctx->i + 1]) || ctx->line[ctx->i
			+ 1] == '_');
	if (ctx->line[ctx->i + 1] == '?')
	{
		process_exit_status_2(ctx->result, &ctx->j);
		ctx->i += 2;
	}
	else if (is_valid_var_start)
	{
		collect_var_name(ctx->line, &ctx->i, var_name);
		process_env_var_2(ctx->result, &ctx->j, var_name, ctx->env);
	}
	else
		ctx->result[ctx->j++] = ctx->line[ctx->i++];
}

char	*special_heredoc_expansion(char *line, char **env)
{
	t_expansion_context	ctx;
	char				*final;

	if (!line)
		return (NULL);
	init_context(&ctx, line, env);
	if (!ctx.result)
		return (NULL);
	while (ctx.line[ctx.i])
	{
		if (ctx.line[ctx.i] == '\'' || ctx.line[ctx.i] == '"')
			handle_quotes_setup(&ctx);
		else if (ctx.line[ctx.i] == '$')
			handle_variable_cases(&ctx);
		else
			ctx.result[ctx.j++] = ctx.line[ctx.i++];
	}
	ctx.result[ctx.j] = '\0';
	final = ft_strdup(ctx.result);
	return (free(ctx.result), final);
}
