/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 08:54:49 by ncapellu          #+#    #+#             */
/*   Updated: 2025/03/06 13:13:32 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ft_printf.h"

int	ft_print_str(va_list args)
{
	char	*str;
	int		size;

	str = va_arg(args, char *);
	if (!str)
		str = "(null)";
	size = 0;
	while (str[size])
	{
		if (write(1, &str[size], 1) == -1)
			return (-1);
		size++;
	}
	return (size);
}
