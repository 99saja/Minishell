/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 12:38:08 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:49:37 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *d, const void *s, size_t n)
{
	unsigned int			i;		
	const unsigned char		*t;
	unsigned char			*p;

	p = (unsigned char *)d;
	t = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		p[i] = t[i];
		i++;
	}
	return (d);
}
/*int main()
{
int i = 0;
char x[] = "ABCDE";
char y[4];
ft_memcpy(y,x,3);
while ( i < 3)
{
	printf("%c",y[i]);
	i++;
}
}*/
