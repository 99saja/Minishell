/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 14:17:12 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:17:14 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	char	*ns;
	size_t	i;

	if (!s || !f)
		return (NULL);
	ns = (char *)malloc(ft_strlen(s) + 1);
	if (!ns)
		return (NULL);
	i = 0;
	while (s[i])
	{
		ns[i] = f(i, s[i]);
		i++;
	}
	ns[i] = '\0';
	return (ns);
}
/*char ft_toupper_r(unsigned int i, char c)
{
    (void)i;
    return ft_toupper(c);
}
int main()
{
	char *d = "abcdefg";
	char *r = ft_strmapi(d,ft_toupper_r);
	printf("%s", r);
}*/
