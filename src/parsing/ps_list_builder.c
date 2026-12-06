/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_list_builder.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 10:11:28 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 17:29:48 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	remove_token(t_token **head, t_token **prev,
		t_token *curr, t_token *next)
{
	if (*prev)
		(*prev)->next = next;
	else
		*head = next;
	free(curr->value);
	free(curr);
}

void	ps_remove_empty_tokens(t_token **head)
{
	t_token	*prev;
	t_token	*curr;
	t_token	*next;

	prev = NULL;
	curr = *head;
	while (curr)
	{
		next = curr->next;
		if (is_empty_word(curr))
			remove_token(head, &prev, curr, next);
		else
			prev = curr;
		curr = next;
	}
}

static int	fill_cmd_node(t_cmd *cmd, t_token **tok)
{
	int	i;
	int	ok;

	i = 0;
	ok = 1;
	cmd->fd_in = -1;
	cmd->fd_out = -1;
	cmd->pid = -1;
	cmd->args = ft_calloc(lb_count_args(*tok) + 1, sizeof(char *));
	if (!cmd->args)
		return (0);
	while (*tok && (*tok)->type != TOKEN_PIPE && ok)
	{
		if ((*tok)->type == TOKEN_WORD)
			ok = lb_add_word_arg(cmd, tok, &i);
		else
			lb_handle_redir(cmd, tok, &ok);
	}
	return (ok);
}

static void	add_cmd_to_list(t_cmd **cmd_list, t_cmd *new)
{
	t_cmd	*cur;

	if (!*cmd_list)
		*cmd_list = new;
	else
	{
		cur = *cmd_list;
		while (cur->next)
			cur = cur->next;
		cur->next = new;
	}
}

void	ps_build_cmd_list(t_cmd **cmd_list, t_token *tok)
{
	t_cmd	*new;

	while (tok)
	{
		new = malloc(sizeof(t_cmd));
		if (!new)
			return ;
		new->redirs = NULL;
		new->next = NULL;
		if (!fill_cmd_node(new, &tok))
		{
			ut_free_cmd_list(new);
			return ;
		}
		add_cmd_to_list(cmd_list, new);
		if (tok && tok->type == TOKEN_PIPE)
			tok = tok->next;
	}
}
