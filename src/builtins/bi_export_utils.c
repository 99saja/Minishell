/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_export_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 14:46:35 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	bi_is_valid_key(char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	i = 1;
	while (str[i])
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static void	sort_env_array(t_env **arr, int n)
{
	int		i;
	int		j;
	t_env	*tmp;

	i = 0;
	while (i < n)
	{
		j = i + 1;
		while (j < n)
		{
			if (ut_strcmp(arr[i]->key, arr[j]->key) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static t_env	**fill_env_arr(t_shell *shell, int n, int *failure)
{
	t_env	**arr;
	t_env	*cur;
	int		i;

	arr = malloc(sizeof(t_env *) * (n + 1));
	if (!arr)
	{
		*failure = 1;
		return (NULL);
	}
	cur = shell->env_list;
	i = 0;
	while (cur)
	{
		arr[i++] = cur;
		cur = cur->next;
	}
	arr[n] = NULL;
	return (arr);
}

void	print_sorted_env(t_shell *shell, int *failure)
{
	int		n;
	t_env	**arr;
	int		i;

	n = count_nodes(shell->env_list);
	arr = fill_env_arr(shell, n, failure);
	if (!arr)
		return ;
	sort_env_array(arr, n);
	i = 0;
	while (arr[i])
		print_one(arr[i++]);
	free(arr);
}
