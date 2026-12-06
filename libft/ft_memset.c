/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:37:01 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:52:01 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned int	x;
	unsigned char	*p;

	p = (unsigned char *)s;
	x = 0;
	while (x < n)
	{
		p[x] = (unsigned char)c;
		x++;
	}
	return (s);
}
