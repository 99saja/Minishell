/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_pointer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 12:23:52 by balmaras          #+#    #+#             */
/*   Updated: 2025/10/31 13:22:53 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_char(char c);

static int	ft_phex(unsigned long n)
{
	int		count;
	char	*base;

	count = 0;
	base = "0123456789abcdef";
	if (n >= 16)
		count += ft_phex(n / 16);
	count += ft_print_char(base[n % 16]);
	return (count);
}

int	ft_print_pointer(void *p)
{
	int	count;

	count = 0;
	if (!p)
		return (write(1, "(nil)", 5));
	count += write(1, "0x", 2);
	count += ft_phex((unsigned long)p);
	return (count);
}
// int main()
// {
// 	int x = 5;
//     int *p ;
// 	p = &x;
//     ft_print_pointer(p);
//     return (0);
// }
