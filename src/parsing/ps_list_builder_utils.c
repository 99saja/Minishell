/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_list_builder_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:03:22 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:11 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	lb_count_args(t_token *tok)
{
	int		count;
	t_token	*tmp;

	count = 0;
	tmp = tok;
	while (tmp && tmp->type != TOKEN_PIPE)
	{
		if (tmp->type == TOKEN_WORD)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

static int	lb_add_redir(t_cmd *cmd, t_token *redir_tok, t_token *file_tok)
{
	t_redir	*new;
	t_redir	*tmp;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (0);
	new->type = redir_tok->type;
	new->file = ft_strdup(file_tok->value);
	new->quoted = file_tok->quoted;
	if (!new->file)
	{
		free(new);
		return (0);
	}
	new->next = NULL;
	if (!cmd->redirs)
		cmd->redirs = new;
	else
	{
		tmp = cmd->redirs;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
	return (1);
}

void	lb_handle_redir(t_cmd *cmd, t_token **tok, int *ok)
{
	if ((*tok)->next)
	{
		if (!lb_add_redir(cmd, *tok, (*tok)->next))
		{
			*ok = 0;
			return ;
		}
		*tok = (*tok)->next->next;
	}
	else
		*tok = (*tok)->next;
}

int	lb_add_word_arg(t_cmd *cmd, t_token **tok, int *i)
{
	char	*arg;

	arg = ft_strdup((*tok)->value);
	if (!arg)
		return (0);
	cmd->args[(*i)++] = arg;
	*tok = (*tok)->next;
	return (1);
}
