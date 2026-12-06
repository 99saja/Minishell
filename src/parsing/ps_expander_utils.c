/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_expander_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 11:57:45 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:55 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*append_char(char *res, char c)
{
	char	tmp[2];
	char	*new;

	tmp[0] = c;
	tmp[1] = '\0';
	new = ft_strjoin(res, tmp);
	free(res);
	return (new);
}

void	handle_quotes(char c, int *in_sq, int *in_dq)
{
	if (c == '\'' && !*in_dq)
		*in_sq = !*in_sq;
	else if (c == '"' && !*in_sq)
		*in_dq = !*in_dq;
}

int	ps_check_unclosed_quotes(char *line)
{
	int	in_sq;
	int	in_dq;
	int	i;

	in_sq = 0;
	in_dq = 0;
	i = 0;
	while (line[i])
	{
		if (in_dq && line[i] == '\\' && line[i + 1])
			i += 2;
		if (line[i] == '\'' && !in_dq)
			in_sq = !in_sq;
		else if (line[i] == '"' && !in_sq)
			in_dq = !in_dq;
		i++;
	}
	return (in_sq || in_dq);
}

static void	mark_spaces(char *val)
{
	int	i;
	int	q[2];

	i = -1;
	q[0] = 0;
	q[1] = 0;
	while (val && val[++i])
	{
		handle_quotes(val[i], &q[0], &q[1]);
		if (!q[0] && !q[1] && ut_is_space(val[i]))
			val[i] = '\x1F';
	}
}

void	split_token_if_needed(t_token **t_ptr)
{
	t_token	*t;
	t_token	*old_nxt;
	char	**a;
	int		i;

	t = *t_ptr;
	old_nxt = t->next;
	mark_spaces(t->value);
	a = ft_split(t->value, '\x1F');
	if (!a || !a[0])
	{
		free(t->value);
		t->value = ft_strdup("");
		return (ut_free_tab(a));
	}
	free(t->value);
	t->value = ft_strdup(a[0]);
	i = 0;
	while (a[++i])
	{
		t->next = ps_new_token(ft_strdup(a[i]), TOKEN_WORD);
		t = t->next;
	}
	t->next = old_nxt;
	ut_free_tab(a);
}
