/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_exec2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:19:00 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/23 13:19:29 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_token_start(char **str)
{
	if (!*str)
		return (NULL);
	return (*str);
}

void	find_token_end(char *start, char **end, const char *delim)
{
	*end = start;
	while (**end && !ft_strchr(delim, **end))
		(*end)++;
}

void	update_str_pointer(char **str, char *end)
{
	if (*end)
	{
		*end = '\0';
		*str = end + 1;
	}
	else
		*str = NULL;
}

char	*ft_strtok(char **str, const char *delim)
{
	char	*start;
	char	*end;

	start = get_token_start(str);
	if (!start)
		return (NULL);
	find_token_end(start, &end, delim);
	update_str_pointer(str, end);
	return (start);
}
