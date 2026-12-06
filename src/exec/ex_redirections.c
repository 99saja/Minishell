/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_redirections.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 10:07:28 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:45:38 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_in(t_redir *redir, t_cmd *cmd)
{
	int	fd;

	if (redir->type == TOKEN_IN)
	{
		fd = open_infile(redir);
		if (fd == -1)
			return (0);
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (redir->type == TOKEN_HEREDOC)
	{
		if (cmd->fd_in != -1)
		{
			dup2(cmd->fd_in, STDIN_FILENO);
			close(cmd->fd_in);
			cmd->fd_in = -1;
		}
	}
	return (1);
}

static int	handle_out(t_redir *redir)
{
	int	fd;

	fd = open_outfile(redir);
	if (fd == -1)
		return (0);
	dup2(fd, STDOUT_FILENO);
	close(fd);
	return (1);
}

static void	handle_redir_in(t_redir *redir, t_cmd *cmd, int *ok)
{
	if (*ok && !handle_in(redir, cmd))
		*ok = 0;
	else if (!*ok && cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
}

int	ex_handle_redirections(t_cmd *cmd)
{
	t_redir	*redir;
	int		ok;

	ok = 1;
	redir = cmd->redirs;
	while (redir)
	{
		if (redir->type == TOKEN_IN || redir->type == TOKEN_HEREDOC)
			handle_redir_in(redir, cmd, &ok);
		else if (redir->type == TOKEN_OUT
			|| redir->type == TOKEN_APPEND)
		{
			if (!handle_out(redir))
				ok = 0;
		}
		redir = redir->next;
	}
	return (ok);
}
