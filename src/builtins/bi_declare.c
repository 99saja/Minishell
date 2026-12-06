/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_declare.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 14:39:15 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_one(t_env *node)
{
	ft_putstr_fd("declare -x ", 1);
	ft_putstr_fd(node->key, 1);
	if (!node->value)
	{
		ft_putstr_fd("\n", 1);
		return ;
	}
	ft_putstr_fd("=\"", 1);
	ft_putstr_fd(node->value, 1);
	ft_putstr_fd("\"\n", 1);
}

static int	count_args(char **args, int start)
{
	int	i;

	i = 0;
	while (args[start + i])
		i++;
	return (i);
}

void	bi_declare(t_shell *shell, char **args)
{
	int		i;
	int		start;
	int		n;
	char	**new_args;

	start = 1;
	while (args[start] && args[start][0] == '-')
		start++;
	n = count_args(args, start);
	new_args = malloc(sizeof(char *) * (n + 2));
	if (!new_args)
		return ;
	new_args[0] = "export";
	i = 0;
	while (i < n)
	{
		new_args[i + 1] = args[start + i];
		i++;
	}
	new_args[n + 1] = NULL;
	bi_export(shell, new_args);
	free(new_args);
}
