/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 12:17:19 by balmaras          #+#    #+#             */
/*   Updated: 2025/10/31 13:22:55 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_char(char c);

int	ft_print_hex(unsigned int n, char format)
{
	int		count;
	char	*hex_lower;
	char	*hex_upper;

	count = 0;
	hex_lower = "0123456789abcdef";
	hex_upper = "0123456789ABCDEF";
	if (n >= 16)
		count += ft_print_hex(n / 16, format);
	if (format == 'x')
		count += ft_print_char(hex_lower[n % 16]);
	else if (format == 'X')
		count += ft_print_char(hex_upper[n % 16]);
	return (count);
}
