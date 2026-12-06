/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 10:20:47 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:18:52 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *hays, const char *need, size_t l)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (!*need)
		return ((char *)hays);
	while (hays[i] && i < l)
	{
		j = 0;
		while (need[j] && (i + j) < l && hays [i + j] == need[j])
			j++;
		if (!need[j])
			return ((char *)(hays + i));
		i++;
	}
	return (NULL);
}
/*int main()
{
	char c[] = "Baya My Name Is Bayan";
	char n[] = "Bayan";
	char *r = ft_strnstr(c,n,25);
	printf("%s\n", r);
	printf("%ld\n", r-c);
}*/
