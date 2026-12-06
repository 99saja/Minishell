/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 14:36:23 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:10:58 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int i, char *))
{
	size_t	i;

	if (!s || !f)
		return ;
	i = 0;
	while (s[i])
	{
		f(i, &s[i]);
		i++;
	}
}
/*void tl(unsigned int i, char *c)
{
	(void)i;
	*c = ft_tolower(*c);
}
int main()
{
	char sd[] = "ABCDEF";
	ft_striteri(sd, tl);
	printf("%s",sd);
	return (0);
}*/
