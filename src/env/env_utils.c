/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:39:35 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*env_find_node(t_env *head, char *key)
{
	while (head)
	{
		if (ut_strcmp(head->key, key) == 0)
			return (head);
		head = head->next;
	}
	return (NULL);
}

char	*env_get_val(t_env *head, char *key)
{
	t_env	*node;

	node = env_find_node(head, key);
	if (!node)
		return (NULL);
	return (node->value);
}

void	env_set_val(t_shell *shell, char *key, char *value)
{
	t_env	*node;
	char	*new_val;

	node = env_find_node(shell->env_list, key);
	if (node)
	{
		new_val = ft_strdup(value);
		if (!new_val)
			return ;
		if (node->value)
			free(node->value);
		node->value = new_val;
		return ;
	}
	env_add_var(&shell->env_list, key, value);
}
