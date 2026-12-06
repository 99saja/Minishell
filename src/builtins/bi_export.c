/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 10:06:36 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:39:16 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	export_error(char *arg, int *failure)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putendl_fd("': not a valid identifier", 2);
	*failure = 1;
}

static void	process_export_arg(t_shell *shell, char *arg, int *failure)
{
	char	*eq;
	char	*key;

	eq = ft_strchr(arg, '=');
	if (eq)
		key = ft_substr(arg, 0, eq - arg);
	else
		key = ft_strdup(arg);
	if (!bi_is_valid_key(key))
	{
		export_error(arg, failure);
		free(key);
		return ;
	}
	if (eq)
		env_set_val(shell, key, eq + 1);
	else if (!env_find_node(shell->env_list, key))
		env_add_var(&shell->env_list, key, NULL);
	free(key);
}

void	bi_export(t_shell *shell, char **args)
{
	int	i;
	int	failure;

	failure = 0;
	if (!args[1])
	{
		print_sorted_env(shell, &failure);
		shell->exit_code = failure;
		return ;
	}
	i = 1;
	while (args[i])
	{
		if (!args[i][0])
			export_error(args[i], &failure);
		else
			process_export_arg(shell, args[i], &failure);
		i++;
	}
	shell->exit_code = failure;
}
