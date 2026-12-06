/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_converter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 15:17:27 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_nodes(t_env *head)
{
	int	n;

	n = 0;
	while (head)
	{
		n++;
		head = head->next;
	}
	return (n);
}

static char	*build_env_entry(t_env *cur)
{
	char	*tmp;
	char	*entry;

	if (!cur->value)
		return (ft_strdup(cur->key));
	tmp = ft_strjoin(cur->key, "=");
	if (!tmp)
		return (NULL);
	entry = ft_strjoin(tmp, cur->value);
	free(tmp);
	return (entry);
}

char	**env_list_to_array(t_env *head)
{
	int		n;
	char	**arr;
	int		i;
	t_env	*cur;

	n = count_nodes(head);
	arr = malloc(sizeof(char *) * (n + 1));
	if (!arr)
		return (NULL);
	cur = head;
	i = 0;
	while (cur)
	{
		arr[i] = build_env_entry(cur);
		if (!arr[i])
		{
			ut_free_tab(arr);
			return (NULL);
		}
		i++;
		cur = cur->next;
	}
	arr[i] = NULL;
	return (arr);
}
