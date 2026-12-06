/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_launcher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 14:49:08 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 17:35:10 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	setup_env_arr(t_shell *shell)
{
	if (shell->env_arr)
		ut_free_tab(shell->env_arr);
	shell->env_arr = env_list_to_array(shell->env_list);
	if (!shell->env_arr)
	{
		ft_putendl_fd("minishell: failed to allocate environment array", 2);
		shell->exit_code = 1;
		return (0);
	}
	return (1);
}

static int	prepare_all_heredocs(t_shell *shell)
{
	t_cmd	*cmd;

	cmd = shell->cmd_list;
	while (cmd)
	{
		if (!ex_early_heredoc(shell, cmd))
			return (0);
		cmd = cmd->next;
	}
	return (1);
}

static void	dispatch_cmd(t_shell *shell, t_cmd *head)
{
	if (!prepare_all_heredocs(shell))
		return ;
	if (!head->next && head->args
		&& head->args[0] && bi_is_builtin(head->args[0]))
		ex_simple_builtin(shell, head);
	else
	{
		signal(SIGINT, SIG_IGN);
		signal(SIGQUIT, SIG_IGN);
		run_pipeline(shell);
		ex_wait_all(shell);
		setup_signals();
	}
}

void	ex_execute_cmds(t_shell *shell)
{
	t_cmd	*head;

	head = shell->cmd_list;
	if (!head || !setup_env_arr(shell))
		return ;
	if (handle_empty_cmd(shell, head))
		return ;
	if (has_only_redirs(head))
	{
		if (!prepare_all_heredocs(shell))
		{
			free_env_arr(shell);
			return ;
		}
		ex_simple_builtin(shell, head);
	}
	else if (head->args && head->args[0])
		dispatch_cmd(shell, head);
	else if (head->redirs || head->next)
		dispatch_cmd(shell, head);
	free_env_arr(shell);
}
