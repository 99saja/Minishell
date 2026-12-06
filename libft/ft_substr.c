/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 11:25:37 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:25:11 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	i;
	size_t	slen;
	size_t	sublen;

	if (!s)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
		return (ft_strdup(""));
	if (slen - start < len)
		sublen = slen - start;
	else
		sublen = len;
	sub = (char *)malloc(sublen + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < sublen)
	{
		sub[i] = s[i + start];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
/*int main()
{
	char *s = "My name is Bayan";
	char *r = ft_substr(s,4,10);
	printf("%s",r);
	free(r);
	return (0);
}*/
