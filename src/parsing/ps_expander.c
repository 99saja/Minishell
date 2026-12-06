/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_expander.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 11:59:27 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:57 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*extract_var(char *str, int *i, t_shell *shell)
{
	int		start;
	char	*key;
	char	*val;

	(*i)++;
	if (str[*i] == '?' && ++(*i))
		return (ft_itoa(shell->exit_code));
	if (str[*i] == '0' && ++(*i))
		return (ft_strdup("minishell"));
	if (ft_isdigit(str[*i]) && ++(*i))
		return (ft_strdup(""));
	start = *i;
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
		(*i)++;
	if (*i == start)
		return (ft_strdup("$"));
	key = ft_substr(str, start, *i - start);
	if (!key)
		return (NULL);
	val = env_get_val(shell->env_list, key);
	free(key);
	if (val)
		return (ft_strdup(val));
	return (ft_strdup(""));
}

static void	expand_dollar(char **res, char *str, int *i, t_shell *shell)
{
	char	*val;
	char	*new;

	val = extract_var(str, i, shell);
	if (!val)
	{
		free(*res);
		*res = NULL;
		return ;
	}
	new = ft_strjoin(*res, val);
	free(*res);
	free(val);
	*res = new;
}

static void	expand_char(char **res, char *str, int *i, t_expand *expand)
{
	if (str[*i] == '\\' && expand->in_dq && str[*i + 1] == '"')
	{
		(*i)++;
		*res = append_char(*res, str[*i]);
		(*i)++;
	}
	else if (str[*i] == '\'' || str[*i] == '"')
	{
		handle_quotes(str[*i], &expand->in_sq, &expand->in_dq);
		*res = append_char(*res, str[*i]);
		(*i)++;
	}
	else if (str[*i] == '$' && !(expand->in_sq) && str[*i + 1] != '\0')
		expand_dollar(res, str, i, expand->shell);
	else
	{
		*res = append_char(*res, str[*i]);
		(*i)++;
	}
}

char	*ps_expand_str(char *str, t_shell *shell)
{
	char		*res;
	int			i;
	t_expand	expand;

	res = ft_strdup("");
	if (!res)
		return (NULL);
	i = 0;
	expand.in_sq = 0;
	expand.in_dq = 0;
	expand.shell = shell;
	while (str[i] && res)
		expand_char(&res, str, &i, &expand);
	return (res);
}

void	ps_expand_tokens(t_token *head, t_shell *shell)
{
	t_token	*tok;
	char	*expanded;

	tok = head;
	while (tok)
	{
		if (tok->type == TOKEN_WORD && !tok->quoted
			&& ft_strchr(tok->value, '$'))
		{
			expanded = ps_expand_str(tok->value, shell);
			if (expanded)
			{
				free(tok->value);
				tok->value = expanded;
				split_token_if_needed(&tok);
			}
		}
		tok = tok->next;
	}
}
