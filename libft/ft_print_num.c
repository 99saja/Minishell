/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_num.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 13:33:01 by balmaras          #+#    #+#             */
/*   Updated: 2025/10/31 13:22:49 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_char(char c);

int	ft_print_num(int n)
{
	int		count;
	long	x;
	char	c;

	count = 0;
	x = n;
	if (x < 0)
	{
		count += ft_print_char('-');
		x = -x;
	}
	if (x >= 10)
		count += ft_print_num(x / 10);
	c = (x % 10) + '0';
	count += ft_print_char(c);
	return (count);
}
