/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_syntax_check.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 12:00:31 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:25 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	print_syn_err(char *token)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	if (!token)
		ft_putstr_fd("newline", 2);
	else
		ft_putstr_fd(token, 2);
	ft_putendl_fd("'", 2);
	return (0);
}

static int	ps_heredocs(t_token *head)
{
	t_token	*tmp;

	tmp = head;
	while (tmp)
	{
		if (tmp->type == TOKEN_HEREDOC && tmp->next
			&& tmp->next->type == TOKEN_WORD && tmp->next->value)
		{
			if (ps_read_heredoc(tmp->next->value))
				return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

static int	check_redir_token(t_token *tmp, t_token *head)
{
	if (!tmp->next)
	{
		if (ps_heredocs(head))
			return (0);
		return (print_syn_err(NULL));
	}
	if (tmp->next->type != TOKEN_WORD)
	{
		if (ps_heredocs(head))
			return (0);
		return (print_syn_err(tmp->next->value));
	}
	return (1);
}

static int	check_pipe_token(t_token *tmp, t_token *head)
{
	if (!tmp->next)
	{
		if (ps_heredocs(head))
			return (0);
		return (print_syn_err(tmp->value));
	}
	if (tmp->next->type == TOKEN_PIPE)
	{
		if (ps_heredocs(head))
			return (0);
		return (print_syn_err(tmp->next->value));
	}
	return (1);
}

int	ps_check_syntax(t_token *tokens)
{
	t_token	*t;

	if (!tokens)
		return (1);
	if (tokens->type == TOKEN_PIPE)
	{
		if (tokens->next && tokens->next->type == TOKEN_PIPE)
			return (print_syn_err("||"));
		return (print_syn_err(tokens->value));
	}
	t = tokens;
	while (t)
	{
		if (t->type == TOKEN_WORD && (!ut_strcmp(t->value, "&&")
				|| !ut_strcmp(t->value, "&") || !ut_strcmp(t->value, ";;")
				|| !ut_strcmp(t->value, "||") || !ut_strcmp(t->value, ";")))
			return (print_syn_err(t->value));
		if (t->type >= TOKEN_IN && t->type <= TOKEN_HEREDOC
			&& !check_redir_token(t, tokens))
			return (0);
		if (t->type == TOKEN_PIPE && !check_pipe_token(t, tokens))
			return (0);
		t = t->next;
	}
	return (1);
}
