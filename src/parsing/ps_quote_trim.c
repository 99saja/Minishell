/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_quote_trim.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:03:30 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:21 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*join_char(char *str, char c)
{
	char	buff[2];
	char	*new_str;

	buff[0] = c;
	buff[1] = '\0';
	new_str = ft_strjoin(str, buff);
	free(str);
	return (new_str);
}

static int	is_quote_to_skip(char c, int *in_sq, int *in_dq)
{
	if (c == '\'' && !(*in_dq))
	{
		*in_sq = !(*in_sq);
		return (1);
	}
	else if (c == '\"' && !(*in_sq))
	{
		*in_dq = !(*in_dq);
		return (1);
	}
	return (0);
}

static char	*remove_quotes_complex(char *str)
{
	char	*res;
	int		i;
	int		in_sq;
	int		in_dq;

	i = 0;
	in_sq = 0;
	in_dq = 0;
	res = ft_strdup("");
	if (!res)
		return (NULL);
	while (str[i] && res)
	{
		if (in_dq && str[i] == '\\' && str[i + 1] == '"')
		{
			res = join_char(res, '"');
			i += 2;
		}
		else if (is_quote_to_skip(str[i], &in_sq, &in_dq))
			i++;
		else
			res = join_char(res, str[i++]);
	}
	return (res);
}

void	ps_trim_quotes(t_token *head)
{
	char	*temp;

	while (head)
	{
		if (head->type == TOKEN_WORD)
		{
			temp = remove_quotes_complex(head->value);
			if (temp)
			{
				if (ft_strlen(temp) < ft_strlen(head->value))
					head->quoted = 1;
				free(head->value);
				head->value = temp;
			}
		}
		head = head->next;
	}
}
