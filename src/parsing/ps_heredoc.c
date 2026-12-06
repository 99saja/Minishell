/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 09:31:03 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:01 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	hd_handle_sigint(int saved, char *line)
{
	dup2(saved, STDIN_FILENO);
	close(saved);
	free(line);
	g_signal_status = 0;
	return (1);
}

static int	hd_check_line(char *line, char *delimiter, int saved)
{
	if (!line || ut_strcmp(line, delimiter) == 0)
	{
		close(saved);
		free(line);
		return (0);
	}
	return (-1);
}

int	ps_read_heredoc(char *delimiter)
{
	char	*line;
	int		saved;
	int		ret;

	saved = dup(STDIN_FILENO);
	while (1)
	{
		setup_signals_continuation();
		line = readline("> ");
		setup_signals();
		if (g_signal_status == SIGINT)
			return (hd_handle_sigint(saved, line));
		ret = hd_check_line(line, delimiter, saved);
		if (ret != -1)
			return (ret);
		free(line);
	}
	return (0);
}

void	ps_prepare_heredocs(t_token *tokens)
{
	t_token	*tmp;

	tmp = tokens;
	while (tmp)
	{
		if (tmp->type == TOKEN_HEREDOC)
		{
			if (tmp->next && tmp->next->value)
				ps_read_heredoc(tmp->next->value);
		}
		tmp = tmp->next;
	}
}
