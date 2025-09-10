/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_error.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 14:40:01 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/24 15:11:57 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_split(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
		return ;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}

char	**free_tab(char **tab, int word_index)
{
	int	i;

	i = 0;
	while (i < word_index)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (NULL);
}

void	handle_sigquit(int sig)
{
	(void)sig;
}
