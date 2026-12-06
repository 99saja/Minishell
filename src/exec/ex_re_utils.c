/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_re_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 14:47:01 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:47:02 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	open_infile(t_redir *redir)
{
	int	fd;

	if (is_ambiguous(redir))
	{
		ft_putendl_fd("minishell: ambiguous redirect", 2);
		return (-1);
	}
	fd = open(redir->file, O_RDONLY);
	if (fd == -1)
	{
		ft_putstr_fd("minishell: ", 2);
		perror(redir->file);
		return (-1);
	}
	return (fd);
}

int	open_outfile(t_redir *redir)
{
	int	fd;
	int	flags;

	if (is_ambiguous(redir))
	{
		ft_putendl_fd("minishell: ambiguous redirect", 2);
		return (-1);
	}
	if (redir->type == TOKEN_APPEND)
		flags = O_WRONLY | O_CREAT | O_APPEND;
	else
		flags = O_WRONLY | O_CREAT | O_TRUNC;
	fd = open(redir->file, flags, 0644);
	if (fd == -1)
	{
		ft_putstr_fd("minishell: ", 2);
		perror(redir->file);
		return (-1);
	}
	return (fd);
}
