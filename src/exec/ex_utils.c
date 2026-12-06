/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 10:09:10 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:19 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_with_error(const char *cmd, const char *msg,
			int code, t_shell *shell)
{
	ft_putstr_fd("minishell: ", 2);
	if (cmd)
		ft_putstr_fd((char *)cmd, 2);
	ft_putstr_fd(": ", 2);
	if (msg)
		ft_putendl_fd((char *)msg, 2);
	core_cleanup_all(shell);
	exit(code);
}

void	connect_pipes(t_cmd *cmd, int *p_fd, int prev_read)
{
	if (prev_read != -1)
	{
		dup2(prev_read, STDIN_FILENO);
		close(prev_read);
	}
	if (cmd->next)
	{
		close(p_fd[0]);
		dup2(p_fd[1], STDOUT_FILENO);
		close(p_fd[1]);
	}
}

void	handle_exec_error(t_cmd *cmd, char *name, t_shell *shell)
{
	int			err;
	struct stat	st;

	err = errno;
	if (name)
		free(name);
	if (!cmd->args || !cmd->args[0])
		exit_with_error("", "command not found", 127, shell);
	if (stat(cmd->args[0], &st) == 0)
	{
		if (S_ISDIR(st.st_mode))
			exit_with_error(cmd->args[0], strerror(EISDIR), 126, shell);
	}
	if (err == EACCES)
		exit_with_error(cmd->args[0], strerror(EACCES), 126, shell);
	if (ft_strchr(cmd->args[0], '/'))
		exit_with_error(cmd->args[0], strerror(err), 127, shell);
	else
		exit_with_error(cmd->args[0], "command not found", 127, shell);
}

int	is_ambiguous(t_redir *redir)
{
	if (!redir->file || !*redir->file)
		return (1);
	if (!redir->quoted && ft_strchr(redir->file, ' '))
		return (1);
	return (0);
}
