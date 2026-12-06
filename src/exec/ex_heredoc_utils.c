/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_heredoc_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 14:26:07 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 14:26:08 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	write_line(int fd, char *line, int expand, t_shell *shell)
{
	char	*expanded;

	if (expand)
	{
		expanded = ps_expand_str(line, shell);
		if (expanded)
		{
			write(fd, expanded, ft_strlen(expanded));
			write(fd, "\n", 1);
			free(expanded);
		}
	}
	else
	{
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
	}
}

static char	*read_hd_line(void)
{
	char	*line;

	line = readline("> ");
	if (!line)
		return (NULL);
	return (line);
}

static void	hd_print_warning(char *delim)
{
	ft_putstr_fd("\nminishell: warning: here-document delimited by "
		"end-of-file (wanted `", 2);
	ft_putstr_fd(delim, 2);
	ft_putendl_fd("')", 2);
}

static void	hd_finish(int fd, char *delim, t_shell *shell, int exit_code)
{
	close(fd);
	free(delim);
	core_cleanup_all(shell);
	exit(exit_code);
}

void	hd_read_lines(int fd, char *delim, int expand, t_shell *shell)
{
	char	*line;

	while (1)
	{
		line = read_hd_line();
		if (g_signal_status == SIGINT)
		{
			if (line)
				free(line);
			hd_finish(fd, delim, shell, 130);
		}
		if (!line)
		{
			hd_print_warning(delim);
			break ;
		}
		if (ut_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		write_line(fd, line, expand, shell);
		free(line);
	}
	hd_finish(fd, delim, shell, 0);
}
