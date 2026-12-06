/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 09:34:29 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:42:22 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	hd_end(pid_t pid, int *p_fd, t_cmd *cmd, t_shell *shell)
{
	int	status;
	int	rc;

	close(p_fd[1]);
	rc = waitpid(pid, &status, 0);
	while (rc == -1 && errno == EINTR)
		rc = waitpid(pid, &status, 0);
	if (rc == -1)
	{
		close(p_fd[0]);
		setup_signals();
		return (0);
	}
	if (!hd_handle_exit(status, p_fd, shell))
		return (0);
	setup_signals();
	cmd->fd_in = p_fd[0];
	return (1);
}

static int	hd_pipe_and_fork(int *p_fd, pid_t *pid, char *delim)
{
	if (pipe(p_fd) == -1)
	{
		free(delim);
		return (0);
	}
	signal(SIGINT, SIG_IGN);
	*pid = fork();
	if (*pid == -1)
	{
		free(delim);
		close(p_fd[0]);
		close(p_fd[1]);
		setup_signals();
		return (0);
	}
	return (1);
}

static int	run_single_heredoc(t_shell *shell, t_cmd *cmd, t_redir *redir)
{
	int		p_fd[2];
	pid_t	pid;
	char	*delim;
	int		old_fd;

	delim = ft_strdup(redir->file);
	if (!delim)
		return (0);
	old_fd = cmd->fd_in;
	if (!hd_pipe_and_fork(p_fd, &pid, delim))
		return (0);
	if (pid == 0)
	{
		cmd->fd_in = old_fd;
		launch_heredoc_child(p_fd, delim, !redir->quoted, shell);
	}
	free(delim);
	cmd->fd_in = -1;
	if (!hd_end(pid, p_fd, cmd, shell))
		return (hd_close_and_return(old_fd, 0));
	return (hd_close_and_return(old_fd, 1));
}

int	ex_early_heredoc(t_shell *shell, t_cmd *cmd)
{
	t_redir	*tmp;

	if (!cmd->redirs)
		return (1);
	tmp = cmd->redirs;
	while (tmp)
	{
		if (tmp->type == TOKEN_HEREDOC)
		{
			if (!run_single_heredoc(shell, cmd, tmp))
				return (0);
		}
		tmp = tmp->next;
	}
	return (1);
}
