/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 12:06:15 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 10:12:19 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *d, const char *s, size_t n)
{
	size_t	i;
	size_t	d_len;
	size_t	s_len;

	i = 0;
	d_len = 0;
	s_len = 0;
	while (s[s_len] != '\0')
	{
		s_len++;
	}
	while (d_len < n && d[d_len] != '\0')
	{
		d_len++;
	}
	if (d_len == n)
		return (n + s_len);
	while (s[i] != '\0' && d_len + i + 1 < n)
	{
		d[d_len + i] = s[i];
		i++;
	}
	if (d_len + i < n)
		d[d_len + i] = '\0';
	return (d_len + s_len);
}
/*
int main(void)
{
	char x[] = "abcdefg";
	char y[10] = "ZYQE";
	ft_strlcat(y,x,10);
	int i = 0;
	while (i < 10)
	{
		printf("%c",y[i]);
		i++;
	}
	return (0);}*/
