/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 12:10:43 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:37:24 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_bzero(void *s, size_t n)
{
	size_t			x;
	unsigned char	*p;

	p = (unsigned char *)s;
	x = 0;
	while (x < n)
	{
		p[x] = 0;
		x++;
	}
	return (s);
}
/*int main(void)
{
	char str[6] = "Bayan";
	ft_bzero(str ,2);
	int i = 0;
	while (i < 5){
	printf("%c" , str[i]);
	i++;
	}
}*/
