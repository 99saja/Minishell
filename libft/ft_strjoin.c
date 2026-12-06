/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:44:20 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:11:10 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*nes;
	size_t	i;
	size_t	j;

	if (s1 == NULL || s2 == NULL)
		return (NULL);
	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	nes = (char *)malloc(s1_len + s2_len + 1);
	if (!nes)
		return (NULL);
	i = 0;
	j = 0;
	while (i < s1_len)
	{
		nes[i] = s1[i];
		i++;
	}
	while (j < s2_len)
		nes[i++] = s2[j++];
	nes[i] = '\0';
	return (nes);
}
/*int main()
{
	char	*j = ft_strjoin("Hello, ", "I am Here!");
	printf("%s",j);
	free(j);
}*/
