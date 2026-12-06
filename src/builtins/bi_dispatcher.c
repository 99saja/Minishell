/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_dispatcher.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:38:48 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	bi_is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (ut_strcmp(cmd, "echo") == 0)
		return (1);
	if (ut_strcmp(cmd, "cd") == 0)
		return (1);
	if (ut_strcmp(cmd, "pwd") == 0)
		return (1);
	if (ut_strcmp(cmd, "export") == 0)
		return (1);
	if (ut_strcmp(cmd, "unset") == 0)
		return (1);
	if (ut_strcmp(cmd, "env") == 0)
		return (1);
	if (ut_strcmp(cmd, "exit") == 0)
		return (1);
	if (ut_strcmp(cmd, "declare") == 0)
		return (1);
	return (0);
}

void	bi_run_builtin(t_shell *shell, t_cmd *cmd)
{
	char	*name;

	if (!cmd || !cmd->args || !cmd->args[0])
		return ;
	name = cmd->args[0];
	if (ut_strcmp(name, "echo") == 0)
		bi_echo(shell, cmd->args);
	else if (ut_strcmp(name, "cd") == 0)
		bi_cd(shell, cmd->args);
	else if (ut_strcmp(name, "pwd") == 0)
		bi_pwd(shell);
	else if (ut_strcmp(name, "export") == 0)
		bi_export(shell, cmd->args);
	else if (ut_strcmp(name, "unset") == 0)
		bi_unset(shell, cmd->args);
	else if (ut_strcmp(name, "env") == 0)
		bi_env(shell, cmd->args);
	else if (ut_strcmp(name, "exit") == 0)
		bi_exit(shell, cmd->args);
	else if (ut_strcmp(name, "declare") == 0)
		bi_declare(shell, cmd->args);
}
