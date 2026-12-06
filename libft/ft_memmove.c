/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 11:15:11 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:50:20 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *d, const void *s, size_t n)
{
	size_t				i;
	const unsigned char	*t;
	unsigned char		*p;

	p = (unsigned char *)d;
	t = (const unsigned char *)s;
	if (d < s)
	{
		i = 0;
		while (i < n)
		{
			p[i] = t[i];
			i++;
		}
	}
	else
	{
		i = n;
		while (i--)
			p[i] = t[i];
	}
	return (d);
}
/*int main()
{
int i = 0;
char x[] = "ABCDE";
char y[4];
ft_memmove(y,x,3);
while ( i < 3)
{
	printf("%c",y[i]);
	i++;
}
}


#include<stddef.h>
#include<stdio.h>
*/
