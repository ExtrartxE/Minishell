/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 14:36:08 by paboute           #+#    #+#             */
/*   Updated: 2025/04/27 19:14:47 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_quote(char c)
{
	return (c == '\'' || c == '"');
}

int	remove_quotes(char **str)
{
	char	*tmp;
	int		len;

	if (!str || !*str)
		return (0);
	len = ft_strlen(*str);
	if (len >= 2 && ((*str)[0] == '\'' || (*str)[0] == '"')
		&& (*str)[len - 1] == (*str)[0])
	{
		tmp = ft_substr(*str, 1, len - 2);
		if (!tmp)
			return (0);
		free(*str);
		*str = tmp;
	}
	return (1);
}
