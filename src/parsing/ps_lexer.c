/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_lexer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:03:19 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:07 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_ttype	get_redir_type(char *s, int i, int *len)
{
	if (s[i] == '<')
	{
		if (s[i + 1] == '<')
		{
			*len = 2;
			return (TOKEN_HEREDOC);
		}
		return (TOKEN_IN);
	}
	if (s[i] == '>')
	{
		if (s[i + 1] == '>')
		{
			*len = 2;
			return (TOKEN_APPEND);
		}
		return (TOKEN_OUT);
	}
	return (TOKEN_OUT);
}

int	add_token_safe(t_token **head, char *content, t_ttype type)
{
	t_token	*tok;

	if (!content)
		return (0);
	tok = ps_new_token(content, type);
	if (!tok)
	{
		free(content);
		return (0);
	}
	ps_add_token(head, tok);
	return (1);
}

static int	handle_separator(char *s, int *i, t_token **head)
{
	t_ttype	type;
	int		len;
	char	*str;

	len = 1;
	if (s[*i] == '|')
		type = TOKEN_PIPE;
	else
		type = get_redir_type(s, *i, &len);
	str = ft_substr(s, *i, len);
	if (!add_token_safe(head, str, type))
		return (0);
	*i += len;
	return (1);
}

int	ps_lexer(char *line, t_token **head)
{
	int	i;

	if (ps_check_unclosed_quotes(line))
		return (0);
	i = 0;
	while (line[i])
	{
		while (line[i] && ut_is_space(line[i]))
			i++;
		if (!line[i])
			break ;
		if (ps_is_separator(line[i]))
		{
			if (!handle_separator(line, &i, head))
				return (0);
		}
		else if (!handle_word(line, &i, head))
			return (0);
	}
	return (1);
}

int	handle_word(char *line, int *i, t_token **head)
{
	int		len;
	char	*str;

	len = get_word_len(&line[*i]);
	str = ft_substr(line, *i, len);
	if (!add_token_safe(head, str, TOKEN_WORD))
		return (0);
	*i += len;
	return (1);
}
