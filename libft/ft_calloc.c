/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 12:35:54 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:38:48 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t			t;
	unsigned char	*p;

	if (nmemb == 0 || size == 0)
		return (malloc(1));
	t = nmemb * size;
	p = (unsigned char *)malloc(sizeof(char) * t);
	if (p == NULL)
		return (NULL);
	ft_bzero(p, t);
	return ((void *)p);
}
/*int main()
{
    int *ar;
    int i;
    ar = (int *)ft_calloc(5, sizeof(int));
    if (ar == NULL)
    {
        printf("Failed\n");
    }
    for (i = 0; i < 5; i++)
        printf("%d\n",ar[i]);

    free(ar);
    return 0;
}*/
