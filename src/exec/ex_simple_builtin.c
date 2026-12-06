/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_simple_builtin.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:16 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	save_fds(t_shell *shell)
{
	shell->saved_stdout = dup(STDOUT_FILENO);
	shell->saved_stdin = dup(STDIN_FILENO);
	if (shell->saved_stdout == -1 || shell->saved_stdin == -1)
	{
		perror("minishell: dup");
		shell->exit_code = 1;
		if (shell->saved_stdout != -1)
		{
			close(shell->saved_stdout);
			shell->saved_stdout = -1;
		}
		if (shell->saved_stdin != -1)
		{
			close(shell->saved_stdin);
			shell->saved_stdin = -1;
		}
		return (0);
	}
	return (1);
}

static void	restore_fds(t_shell *shell)
{
	dup2(shell->saved_stdout, STDOUT_FILENO);
	dup2(shell->saved_stdin, STDIN_FILENO);
	close(shell->saved_stdout);
	close(shell->saved_stdin);
	shell->saved_stdout = -1;
	shell->saved_stdin = -1;
}

void	ex_simple_builtin(t_shell *shell, t_cmd *cmd)
{
	if (!save_fds(shell))
		return ;
	if (!ex_handle_redirections(cmd))
	{
		if (cmd->fd_in != -1)
		{
			close(cmd->fd_in);
			cmd->fd_in = -1;
		}
		shell->exit_code = 1;
		restore_fds(shell);
		return ;
	}
	bi_run_builtin(shell, cmd);
	restore_fds(shell);
}
