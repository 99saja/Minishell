/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_unsigned.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 11:53:39 by balmaras          #+#    #+#             */
/*   Updated: 2025/10/31 13:23:02 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_char(char c);

int	ft_print_unsigned(unsigned int x)
{
	int	count;

	count = 0;
	if (x >= 10)
		count += ft_print_unsigned(x / 10);
	count += ft_print_char((x % 10) + '0');
	return (count);
}
