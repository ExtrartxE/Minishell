/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 15:55:31 by ncapellu          #+#    #+#             */
/*   Updated: 2025/03/06 13:15:13 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
}
/*
#include <stdio.h>

int main(void)
{
	char str[20] = "Bonjour 19";
	printf("Avant : %s\n", str);
	ft_bzero(str, 5);
	//bzero(str, 5);
	printf("Apres : %s\n", str);
	return 0;
}
*/