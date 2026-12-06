/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:02:55 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:36 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	set_node_value(t_env *node, char *str, int i)
{
	if (str[i] != '=')
	{
		node->value = NULL;
		return (1);
	}
	node->value = ft_strdup(str + i + 1);
	if (!node->value)
	{
		free(node->key);
		free(node);
		return (0);
	}
	return (1);
}

static t_env	*create_env_node(char *str)
{
	t_env	*node;
	int		i;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	node->key = ft_substr(str, 0, i);
	if (!node->key)
	{
		free(node);
		return (NULL);
	}
	node->next = NULL;
	if (!set_node_value(node, str, i))
		return (NULL);
	return (node);
}

static void	append_env_node(t_env **head, t_env *new_node)
{
	t_env	*temp;

	if (!new_node)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	temp = *head;
	while (temp->next)
		temp = temp->next;
	temp->next = new_node;
}

static void	init_env_list(t_shell *shell, char **envp)
{
	int	i;

	i = 0;
	shell->env_list = NULL;
	while (envp[i])
	{
		append_env_node(&shell->env_list, create_env_node(envp[i]));
		i++;
	}
}

void	core_init_shell(t_shell *shell, char **envp)
{
	int		fd;
	char	*line;

	shell->exit_code = 0;
	shell->name = "minishell";
	shell->saved_stdout = -1;
	shell->saved_stdin = -1;
	init_env_list(shell, envp);
	fd = open(".minishell_history", O_RDONLY);
	if (fd >= 0)
	{
		line = get_next_line(fd);
		while (line)
		{
			if (line[ft_strlen(line) - 1] == '\n')
				line[ft_strlen(line) - 1] = '\0';
			if (line[0])
				add_history(line);
			free(line);
			line = get_next_line(fd);
		}
		close(fd);
	}
}
