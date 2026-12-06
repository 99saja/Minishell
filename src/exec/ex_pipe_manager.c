/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_pipe_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:05 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ex_create_pipe(int *p_fd)
{
	if (pipe(p_fd) == -1)
	{
		ft_putstr_fd("minishell: pipe: ", 2);
		perror(NULL);
		ft_putstr_fd("minishell: pipe failed", 2);
		ft_putstr_fd("\n", 2);
		return (0);
	}
	return (1);
}

void	ex_parent_process(t_cmd *cmd, int *p_fd, int *prev_read)
{
	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	if (*prev_read != -1)
		close(*prev_read);
	if (cmd->next)
	{
		close(p_fd[1]);
		*prev_read = p_fd[0];
	}
	else
		*prev_read = -1;
}
