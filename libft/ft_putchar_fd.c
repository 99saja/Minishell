/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 09:16:42 by balmaras          #+#    #+#             */
/*   Updated: 2025/09/01 09:56:43 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}
/*int main()
{
ft_putchar_fd('B',1);
int myf = open("myf.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
ft_putchar_fd('A',myf);
close(myf);
return (0);
}*/
//#include <fcntl.h> 
