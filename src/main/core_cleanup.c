/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_cleanup.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:02:53 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:51 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	free_env_list(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		if (env->key)
			free(env->key);
		if (env->value)
			free(env->value);
		free(env);
		env = tmp;
	}
}

void	core_cleanup_loop(t_shell *shell)
{
	if (!shell)
		return ;
	if (shell->cmd_list)
	{
		ut_free_cmd_list(shell->cmd_list);
		shell->cmd_list = NULL;
	}
	if (shell->env_arr)
	{
		ut_free_tab(shell->env_arr);
		shell->env_arr = NULL;
	}
}

void	core_cleanup_all(t_shell *shell)
{
	if (!shell)
		return ;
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
	core_cleanup_loop(shell);
	if (shell->env_list)
	{
		free_env_list(shell->env_list);
		shell->env_list = NULL;
	}
	rl_clear_history();
}
