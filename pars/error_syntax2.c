/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_syntax2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:43:03 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 12:44:51 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	print_syntax_error(const char *token)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	ft_putstr_fd(token, 2);
	ft_putstr_fd("'\n", 2);
	g_exit_status = 2;
	return (0);
}

int	check_redir_newline_error(const char *line, int i)
{
	const char	*token;
	int			len;

	token = get_unexpected_token(line, i);
	len = ft_strlen(token);
	if (!line[i + len]
		|| (line[i + len] == ' ' && !line[i + len + 1]))
		return (print_syntax_error("newline"));
	return (print_syntax_error(token));
}

static int	is_invalid_redir(const char *line, int j)
{
	while (line[j] && is_space(line[j]))
		j++;
	if (!line[j])
		return (print_syntax_error("newline"));
	if (line[j] == '|' || line[j] == '<'
		|| line[j] == '>' || line[j] == ';')
		return (print_syntax_error(get_unexpected_token(line, j)));
	return (0);
}

int	print_redir_error(const char *line)
{
	int	i;
	int	j;
	int	redir_len;

	i = 0;
	while (line[i])
	{
		if (line[i] == '>' || line[i] == '<')
		{
			j = i;
			redir_len = 1;
			if (line[j + 1] == line[j])
				redir_len = 2;
			j += redir_len;
			if (is_invalid_redir(line, j))
				return (1);
		}
		i++;
	}
	return (0);
}

int	print_pipe_error(const char *line)
{
	int	i;

	i = 0;
	while (is_space(line[i]))
		i++;
	if (line[i] == '|')
		return (print_syntax_error("|"));
	while (line[i])
	{
		if (line[i] == '|')
		{
			i++;
			while (is_space(line[i]))
				i++;
			if (!line[i])
				return (print_syntax_error("newline"));
			if (line[i] == '|' || line[i] == ';')
				return (print_syntax_error("|"));
		}
		i++;
	}
	return (0);
}
