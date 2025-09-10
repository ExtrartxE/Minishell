/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_pipes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 13:20:09 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 09:28:50 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_pipe_error(const char *line, int *i)
{
	(*i)++;
	while (line[*i] && ft_isspace(line[*i]))
		(*i)++;
	if (line[*i] == '|')
	{
		print_syntax_error("|");
		return (0);
	}
	return (1);
}

static int	check_redir_error(const char *line, int *i)
{
	char	c;

	c = line[*i];
	(*i)++;
	if (line[*i] == c)
		(*i)++;
	while (line[*i] && ft_isspace(line[*i]))
		(*i)++;
	if (line[*i] == '|')
	{
		print_syntax_error("|");
		return (0);
	}
	return (1);
}

int	check_pipes_and_point_comma(const char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '|')
		{
			if (!check_pipe_error(line, &i))
				return (0);
		}
		else if (line[i] == '>' || line[i] == '<')
		{
			if (!check_redir_error(line, &i))
				return (0);
		}
		else
			i++;
	}
	return (1);
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}
