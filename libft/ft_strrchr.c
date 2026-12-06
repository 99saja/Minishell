/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 14:04:12 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:23:53 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	*l;

	l = NULL;
	while (*s)
	{
		if (*s == (char) c)
			l = (char *)s;
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (l);
}
// int main() {
//     char x[] = "abwewe";
// 	char *r = ft_strrchr(x,101);
// 	if (r)
// 		printf("%ld",r - x);
// 	else
// 		printf("no");

//     return 0;
// }