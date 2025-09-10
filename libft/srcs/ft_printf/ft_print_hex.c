/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 10:58:03 by ncapellu          #+#    #+#             */
/*   Updated: 2025/03/06 13:12:52 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ft_printf.h"

int	ft_print_hex_bis(unsigned long num, char *base)
{
	int	size;

	size = 0;
	if (num >= 16)
	{
		size += ft_print_hex_bis(num / 16, base);
		if (size == -1)
			return (-1);
	}
	if (write(1, &base[num % 16], 1) == -1)
		return (-1);
	size++;
	return (size);
}

int	ft_print_hex(va_list args, int uppercase)
{
	unsigned long	num;
	char			*base;
	int				size;

	num = va_arg(args, unsigned int);
	base = NULL;
	if (uppercase == 1)
		base = "0123456789ABCDEF";
	else if (uppercase == 0)
		base = "0123456789abcdef";
	size = 0;
	size += ft_print_hex_bis(num, base);
	if (size == -1)
		return (-1);
	return (size);
}
