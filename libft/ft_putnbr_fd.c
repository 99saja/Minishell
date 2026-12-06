/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 09:55:43 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:53:24 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_fd(int n, int fd)
{
	long	x;

	x = n;
	if (x < 0)
	{
		ft_putchar_fd('-', fd);
		x = -x;
	}
	if (x >= 10)
	{
		ft_putnbr_fd(x / 10, fd);
	}
	ft_putchar_fd((x % 10) + '0', fd);
}
/*int main()
{
	ft_putnbr_fd(-2147483648,1);
	return (0);
}*/
