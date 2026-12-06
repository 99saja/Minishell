/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 10:35:27 by balmaras          #+#    #+#             */
/*   Updated: 2025/10/31 13:23:07 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_h_format(va_list a, char format)
{
	if (format == 'c')
		return (ft_print_char(va_arg(a, int)));
	else if (format == 's')
		return (ft_print_str(va_arg(a, char *)));
	else if (format == 'd' || format == 'i')
		return (ft_print_num(va_arg(a, int)));
	else if (format == 'x')
		return (ft_print_hex(va_arg(a, unsigned int), 'x'));
	else if (format == 'X')
		return (ft_print_hex(va_arg(a, unsigned int), 'X'));
	else if (format == 'u')
		return (ft_print_unsigned(va_arg(a, unsigned int)));
	else if (format == 'p')
		return (ft_print_pointer(va_arg(a, void *)));
	else if (format == '%')
		return (ft_print_char('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	a;
	int		i;
	int		count;

	i = 0;
	count = 0;
	va_start(a, format);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			count += ft_h_format(a, format[i + 1]);
			i++;
		}
		else
			count += ft_print_char(format[i]);
		i++;
	}
	va_end(a);
	return (count);
}
