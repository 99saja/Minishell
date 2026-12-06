/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:39:19 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	bi_pwd(t_shell *shell)
{
	char	*cwd;
	char	*env_pwd;

	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		ft_putendl_fd(cwd, 1);
		free(cwd);
		shell->exit_code = 0;
		return ;
	}
	env_pwd = env_get_val(shell->env_list, "PWD");
	if (env_pwd)
	{
		ft_putendl_fd(env_pwd, 1);
		shell->exit_code = 0;
		return ;
	}
	perror("minishell: pwd");
	shell->exit_code = 1;
}
