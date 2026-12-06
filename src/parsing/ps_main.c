/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_main.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 09:30:51 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:18 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ps_free_tokens(t_token *head)
{
	t_token	*temp;

	while (head)
	{
		temp = head->next;
		if (head->value)
			free(head->value);
		free(head);
		head = temp;
	}
}

int	ps_needs_more(t_token *head)
{
	t_token	*tmp;

	if (!head || head->type == TOKEN_PIPE)
		return (0);
	tmp = head;
	while (tmp && tmp->next)
	{
		if (tmp->type == TOKEN_PIPE && tmp->next->type == TOKEN_PIPE)
			return (0);
		tmp = tmp->next;
	}
	if (tmp->type == TOKEN_PIPE)
		return (1);
	return (0);
}

int	ps_line_is_incomplete(char *line)
{
	t_token	*tokens;
	int		result;

	if (ps_check_unclosed_quotes(line))
		return (1);
	tokens = NULL;
	if (!ps_lexer(line, &tokens))
	{
		ps_free_tokens(tokens);
		return (0);
	}
	result = ps_needs_more(tokens);
	ps_free_tokens(tokens);
	return (result);
}

static int	ps_process_tokens(t_token **tokens, t_shell *shell)
{
	if (!ps_check_syntax(*tokens))
	{
		shell->exit_code = 2;
		ps_free_tokens(*tokens);
		return (0);
	}
	ps_expand_tokens(*tokens, shell);
	ps_trim_quotes(*tokens);
	ps_remove_empty_tokens(tokens);
	ps_build_cmd_list(&shell->cmd_list, *tokens);
	ps_free_tokens(*tokens);
	return (1);
}

int	ps_line_to_cmd(char *line, t_shell *shell)
{
	t_token	*tokens;

	if (ps_check_unclosed_quotes(line))
	{
		ft_putendl_fd("minishell: syntax error: unclosed quotes", 2);
		shell->exit_code = 2;
		return (0);
	}
	tokens = NULL;
	if (!ps_lexer(line, &tokens))
	{
		ps_free_tokens(tokens);
		return (0);
	}
	return (ps_process_tokens(&tokens, shell));
}
