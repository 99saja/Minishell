/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 09:32:32 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:43 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*handle_eof_or_sig(char *l, char *n, int s, t_shell *sh)
{
	if (g_signal_status == SIGINT)
	{
		dup2(s, STDIN_FILENO);
		close(s);
		sh->exit_code = 130;
		g_signal_status = 0;
		free(l);
		free(n);
		return (NULL);
	}
	close(s);
	ft_putendl_fd("minishell: syntax error: unexpected end of file", 2);
	sh->exit_code = 2;
	free(l);
	return (NULL);
}

static char	*read_continuation(char *line, t_shell *shell)
{
	char	*next;
	char	*tmp;
	int		saved;

	while (1)
	{
		saved = dup(STDIN_FILENO);
		setup_signals_continuation();
		next = readline("> ");
		setup_signals();
		if (g_signal_status == SIGINT || !next)
			return (handle_eof_or_sig(line, next, saved, shell));
		close(saved);
		tmp = ft_strjoin(line, "\n");
		free(line);
		line = ft_strjoin(tmp, next);
		free(tmp);
		free(next);
		if (!line || !ps_line_is_incomplete(line))
			return (line);
	}
}

static void	log_history_to_file(char *line)
{
	int	fd;

	fd = open(".minishell_history", O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd >= 0)
	{
		ft_putendl_fd(line, fd);
		close(fd);
	}
}

static char	*complete_line(char *line, t_shell *shell)
{
	char	*dup_l;
	char	*full;

	dup_l = ft_strdup(line);
	if (!dup_l)
		return (NULL);
	full = read_continuation(dup_l, shell);
	if (!full)
		return (NULL);
	add_history(full);
	return (full);
}

void	process_line(t_shell *shell, char *line)
{
	char	*full_line;

	full_line = line;
	if (ps_line_is_incomplete(full_line))
	{
		full_line = complete_line(full_line, shell);
		if (!full_line)
			return ;
	}
	else
		add_history(line);
	log_history_to_file(full_line);
	if (!ps_line_to_cmd(full_line, shell))
	{
		if (full_line != line)
			free(full_line);
		return ;
	}
	if (full_line != line)
		free(full_line);
	ex_execute_cmds(shell);
	check_signals(shell);
}
