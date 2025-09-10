/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 12:58:33 by ncapellu          #+#    #+#             */
/*   Updated: 2025/03/28 15:38:54 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

int	ft_strncmp(const char *s1, const char *s2, unsigned int n)
{
	unsigned int	i;

	i = 0;
	while ((s1[i] || s2[i]) && i < n)
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}
/*

#include <stdio.h>

int	main(void)
{
	char tab1 [] = "TestTestA";
	// char tab2 [] = "Test";
	char tab3 [] = "TestTest";
	int res = ft_strncmp(tab3, tab1, 20);

	printf("Resultat du strcmp : %d", res);

	return 0;
}
*/