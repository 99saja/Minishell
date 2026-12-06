/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_list_builder_utils2.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 15:16:37 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 17:15:29 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_only_spaces(char *str)
{
	int	i;

	if (!str)
		return (1);
	i = 0;
	while (str[i])
	{
		if (!ut_is_space(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	is_empty_word(t_token *curr)
{
	return (curr->type == TOKEN_WORD && !curr->quoted && curr->value
		&& (curr->value[0] == '\0' || is_only_spaces(curr->value)));
}
