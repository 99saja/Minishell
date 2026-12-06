/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_heredoc_utils2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 14:39:24 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:41:43 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	hd_sigint(int sig)
{
	(void)sig;
	g_signal_status = SIGINT;
	write(STDOUT_FILENO, "\n", 1);
	close(STDIN_FILENO);
}

int	hd_close_and_return(int old_fd, int ret)
{
	if (old_fd != -1)
		close(old_fd);
	return (ret);
}

void	launch_heredoc_child(int *p_fd, char *delim,
				int expand, t_shell *shell)
{
	struct sigaction	sa;

	sa.sa_handler = hd_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
	close_cmd_pipes(shell);
	close(p_fd[0]);
	hd_read_lines(p_fd[1], delim, expand, shell);
}

int	hd_handle_exit(int status, int *p_fd, t_shell *shell)
{
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
	{
		shell->exit_code = 130;
		g_signal_status = SIGINT;
		close(p_fd[0]);
		rl_on_new_line();
		setup_signals();
		return (0);
	}
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		shell->exit_code = 130;
		g_signal_status = SIGINT;
		close(p_fd[0]);
		write(STDOUT_FILENO, "\n", 1);
		rl_on_new_line();
		setup_signals();
		return (0);
	}
	return (1);
}
