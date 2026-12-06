/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_wait_status.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:29 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_signal_status(t_shell *shell, int status)
{
	int	sig;

	sig = WTERMSIG(status);
	shell->exit_code = 128 + sig;
	if (sig == SIGQUIT)
		ft_putendl_fd("Quit (core dumped)", 2);
	if (sig == SIGINT)
		write(1, "\n", 1);
}

static pid_t	get_last_pid(t_shell *shell)
{
	t_cmd	*cmd;
	pid_t	last;

	last = -1;
	cmd = shell->cmd_list;
	while (cmd)
	{
		if (cmd->pid > 0)
			last = cmd->pid;
		cmd = cmd->next;
	}
	return (last);
}

void	ex_wait_all(t_shell *shell)
{
	int		status;
	pid_t	pid;
	pid_t	last_pid;

	last_pid = get_last_pid(shell);
	pid = waitpid(-1, &status, 0);
	while (pid > 0)
	{
		if (pid == last_pid)
		{
			if (WIFEXITED(status))
				shell->exit_code = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				handle_signal_status(shell, status);
		}
		pid = waitpid(-1, &status, 0);
	}
}
