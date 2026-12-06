/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_utils2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 17:32:52 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 17:33:18 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_empty_cmd(t_shell *shell, t_cmd *head)
{
	if (head->args && head->args[0] && head->args[0][0] == '\0')
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(head->args[0], 2);
		ft_putendl_fd(": command not found", 2);
		shell->exit_code = 127;
		free_env_arr(shell);
		return (1);
	}
	return (0);
}
