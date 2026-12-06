/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_token_handler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 12:00:37 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:29 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*ps_new_token(char *content, t_ttype type)
{
	t_token	*tok;

	tok = malloc(sizeof(t_token));
	if (!tok)
		return (NULL);
	tok->value = content;
	tok->type = type;
	tok->quoted = 0;
	tok->next = NULL;
	return (tok);
}

void	ps_add_token(t_token **head, t_token *new)
{
	t_token	*cur;

	if (!new)
		return ;
	if (!*head)
	{
		*head = new;
		return ;
	}
	cur = *head;
	while (cur->next)
		cur = cur->next;
	cur->next = new;
}

int	ps_is_separator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

int	get_word_len(char *s)
{
	int		i;
	char	quote;

	i = 0;
	while (s[i] && !ps_is_separator(s[i]) && !ut_is_space(s[i]))
	{
		if (s[i] == '\'' || s[i] == '\"')
		{
			quote = s[i++];
			while (s[i] && s[i] != quote)
			{
				if (quote == '"' && s[i] == '\\' && s[i + 1] == '"')
					i++;
				i++;
			}
			if (s[i] == quote)
				i++;
		}
		else
			i++;
	}
	return (i);
}
