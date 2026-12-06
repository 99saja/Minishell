/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_launcher_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 15:04:00 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 15:07:23 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	hd_pipe_fail_cleanup(t_shell *shell, t_cmd *cmd,
			int *prev_read)
{
	t_cmd	*tmp;

	if (*prev_read != -1)
	{
		close(*prev_read);
		*prev_read = -1;
	}
	if (cmd->fd_in != -1)
	{
		close(cmd->fd_in);
		cmd->fd_in = -1;
	}
	tmp = cmd->next;
	while (tmp)
	{
		if (tmp->fd_in != -1)
		{
			close(tmp->fd_in);
			tmp->fd_in = -1;
		}
		tmp = tmp->next;
	}
	shell->exit_code = 1;
}

int	run_one_cmd(t_shell *shell, t_cmd *cmd, int *p_fd, int *prev_read)
{
	if (cmd->next && !ex_create_pipe(p_fd))
	{
		hd_pipe_fail_cleanup(shell, cmd, prev_read);
		return (0);
	}
	cmd->pid = fork();
	if (cmd->pid == -1)
		return (ex_fork_fail(shell, cmd, p_fd, *prev_read));
	if (cmd->pid == 0)
		ex_child_process(cmd, shell, p_fd, *prev_read);
	else
		ex_parent_process(cmd, p_fd, prev_read);
	return (1);
}

void	close_cmd_pipes(t_shell *shell)
{
	t_cmd	*cmd;

	cmd = shell->cmd_list;
	while (cmd)
	{
		if (cmd->fd_in != -1)
		{
			close(cmd->fd_in);
			cmd->fd_in = -1;
		}
		if (cmd->fd_out != -1)
		{
			close(cmd->fd_out);
			cmd->fd_out = -1;
		}
		cmd = cmd->next;
	}
}

void	run_pipeline(t_shell *shell)
{
	t_cmd	*cmd;
	int		p_fd[2];
	int		prev_read;

	cmd = shell->cmd_list;
	prev_read = -1;
	while (cmd)
	{
		if (!run_one_cmd(shell, cmd, p_fd, &prev_read))
			return ;
		cmd = cmd->next;
	}
	if (prev_read != -1)
		close(prev_read);
	close_cmd_pipes(shell);
}
