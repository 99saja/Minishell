/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_manager.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:39:30 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	append_to_list(t_env **head, t_env *node)
{
	t_env	*cur;

	if (!*head)
	{
		*head = node;
		return ;
	}
	cur = *head;
	while (cur->next)
		cur = cur->next;
	cur->next = node;
}

void	env_add_var(t_env **head, char *key, char *val)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	if (!node)
		return ;
	node->key = ft_strdup(key);
	if (!node->key)
	{
		free(node);
		return ;
	}
	if (val)
	{
		node->value = ft_strdup(val);
		if (!node->value)
		{
			free(node->key);
			free(node);
			return ;
		}
	}
	else
		node->value = NULL;
	node->next = NULL;
	append_to_list(head, node);
}

static void	free_env_node(t_env *node)
{
	free(node->key);
	if (node->value)
		free(node->value);
	free(node);
}

void	env_remove_var(t_shell *shell, char *key)
{
	t_env	*cur;
	t_env	*prev;
	t_env	*tmp;

	cur = shell->env_list;
	prev = NULL;
	while (cur)
	{
		if (ut_strcmp(cur->key, key) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				shell->env_list = cur->next;
			tmp = cur;
			cur = cur->next;
			free_env_node(tmp);
			continue ;
		}
		prev = cur;
		cur = cur->next;
	}
}
