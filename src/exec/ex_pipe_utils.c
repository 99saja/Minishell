/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_pipe_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:08 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ex_hd_fail(t_shell *shell, t_cmd *curr, int prev_read, int *p_fd)
{
	if (prev_read != -1)
		close(prev_read);
	if (curr->next)
	{
		close(p_fd[0]);
		close(p_fd[1]);
	}
	if (curr->fd_in != -1)
	{
		close(curr->fd_in);
		curr->fd_in = -1;
	}
	shell->exit_code = 130;
}

int	ex_fork_fail(t_shell *shell, t_cmd *curr, int *p_fd, int prev_read)
{
	if (prev_read != -1)
		close(prev_read);
	if (curr->next)
	{
		close(p_fd[0]);
		close(p_fd[1]);
	}
	if (curr->fd_in != -1)
	{
		close(curr->fd_in);
		curr->fd_in = -1;
	}
	shell->exit_code = 1;
	return (0);
}

int	has_only_redirs(t_cmd *head)
{
	return (!head->next
		&& (!head->args || !head->args[0])
		&& head->redirs);
}

void	free_env_arr(t_shell *shell)
{
	ut_free_tab(shell->env_arr);
	shell->env_arr = NULL;
}
