/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_child_proc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:25:54 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_slash_path_error(t_shell *shell, t_cmd *cmd, int err)
{
	struct stat	st;

	if (stat(cmd->args[0], &st) == 0)
	{
		if ((st.st_mode & S_IFMT) == S_IFDIR)
			exit_with_error(cmd->args[0], strerror(EISDIR),
				126, shell);
		if (err == EACCES)
			exit_with_error(cmd->args[0], strerror(EACCES),
				126, shell);
	}
	exit_with_error(cmd->args[0], strerror(err), 127, shell);
}

static void	handle_path_error(t_shell *shell, t_cmd *cmd)
{
	int	err;

	err = errno;
	if (ft_strchr(cmd->args[0], '/'))
		handle_slash_path_error(shell, cmd, err);
	else if (!env_get_val(shell->env_list, "PATH"))
		exit_with_error(cmd->args[0],
			"No such file or directory", 127, shell);
	else
		exit_with_error(cmd->args[0],
			"command not found", 127, shell);
}

static void	close_all_cmd_fds(t_shell *shell)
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

static void	ex_prepare(t_shell *shell, t_cmd *cmd, int *p_fd, int prev_read)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	connect_pipes(cmd, p_fd, prev_read);
	if (!ex_handle_redirections(cmd))
	{
		close_all_cmd_fds(shell);
		core_cleanup_all(shell);
		exit(1);
	}
	close_all_cmd_fds(shell);
	if (!cmd->args || !cmd->args[0])
	{
		core_cleanup_all(shell);
		exit(0);
	}
}

void	ex_child_process(t_cmd *cmd, t_shell *shell, int *p_fd, int prev_read)
{
	char			*path;
	struct stat		st;

	ex_prepare(shell, cmd, p_fd, prev_read);
	if (bi_is_builtin(cmd->args[0]))
	{
		bi_run_builtin(shell, cmd);
		core_cleanup_all(shell);
		exit(shell->exit_code);
	}
	path = ex_find_path(cmd->args[0], shell->env_arr);
	if (!path)
		handle_path_error(shell, cmd);
	if (stat(path, &st) == 0 && (st.st_mode & S_IFMT) == S_IFDIR)
	{
		free(path);
		exit_with_error(cmd->args[0], strerror(EISDIR), 126, shell);
	}
	execve(path, cmd->args, shell->env_arr);
	handle_exec_error(cmd, path, shell);
}
