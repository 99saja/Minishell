/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_heredoc_quotes.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:02:20 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:38:43 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*strip_quotes(char *delim)
{
	char	*result;
	int		i;
	int		j;

	result = malloc(ft_strlen(delim) + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (delim[i])
	{
		if (delim[i] != '\'' && delim[i] != '"')
			result[j++] = delim[i];
		i++;
	}
	result[j] = '\0';
	return (result);
}

char	*hd_strip_quotes(char *delim, int *expand)
{
	*expand = 1;
	if (!ft_strchr(delim, '\'') && !ft_strchr(delim, '"'))
		return (ft_strdup(delim));
	*expand = 0;
	return (strip_quotes(delim));
}
