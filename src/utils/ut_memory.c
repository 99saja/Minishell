/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ut_memory.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:40 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ut_free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

void	ut_free_cmd_list(t_cmd *cmd)
{
	t_cmd	*next;
	t_redir	*redir;
	t_redir	*rnext;

	while (cmd)
	{
		next = cmd->next;
		if (cmd->args)
			ut_free_tab(cmd->args);
		redir = cmd->redirs;
		while (redir)
		{
			rnext = redir->next;
			if (redir->file)
				free(redir->file);
			free(redir);
			redir = rnext;
		}
		if (cmd->fd_in != -1)
			close(cmd->fd_in);
		if (cmd->fd_out != -1)
			close(cmd->fd_out);
		free(cmd);
		cmd = next;
	}
}

void	close_all_fds(void)
{
	int	fd;

	fd = 3;
	while (fd < 1024)
		close(fd++);
}
