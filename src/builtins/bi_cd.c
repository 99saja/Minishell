/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:40 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:38:34 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_pwd_env(t_shell *shell)
{
	char	*cwd;
	char	*oldpwd;

	oldpwd = env_get_val(shell->env_list, "PWD");
	if (oldpwd)
		env_set_val(shell, "OLDPWD", oldpwd);
	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putendl_fd(strerror(errno), 2);
		shell->exit_code = 1;
		return ;
	}
	env_set_val(shell, "PWD", cwd);
	free(cwd);
}

static char	*get_target_path(t_shell *shell, char **args)
{
	char	*oldpwd;

	if (!args[1] || ut_strcmp(args[1], "~") == 0)
		return (env_get_val(shell->env_list, "HOME"));
	if (ut_strcmp(args[1], "-") == 0)
	{
		oldpwd = env_get_val(shell->env_list, "OLDPWD");
		if (!oldpwd)
		{
			ft_putendl_fd("minishell: cd: OLDPWD not set", 2);
			return (NULL);
		}
		ft_putendl_fd(oldpwd, 1);
		return (oldpwd);
	}
	return (args[1]);
}

static int	validate_cd_args(t_shell *shell, char **args)
{
	if (args[1] && args[2])
	{
		ft_putendl_fd("minishell: cd: too many arguments", 2);
		shell->exit_code = 1;
		return (0);
	}
	return (1);
}

static void	cd_error(t_shell *shell, char *target, char *msg)
{
	ft_putstr_fd("minishell: cd: ", 2);
	if (target)
	{
		ft_putstr_fd(target, 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putendl_fd(msg, 2);
	shell->exit_code = 1;
}

void	bi_cd(t_shell *shell, char **args)
{
	char	*target;

	if (!validate_cd_args(shell, args))
		return ;
	if (args[1] && args[1][0] == '\0')
	{
		shell->exit_code = 0;
		return ;
	}
	target = get_target_path(shell, args);
	if (!target)
	{
		if (!args[1])
			cd_error(shell, NULL, "HOME not set");
		return ;
	}
	if (chdir(target) == -1)
	{
		cd_error(shell, target, strerror(errno));
		return ;
	}
	update_pwd_env(shell);
	shell->exit_code = 0;
}
