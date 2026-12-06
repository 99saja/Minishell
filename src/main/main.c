/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 11:57:36 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:46 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal_status = 0;

void	check_signals(t_shell *shell)
{
	if (g_signal_status == SIGINT)
	{
		shell->exit_code = 130;
		g_signal_status = 0;
	}
}

void	exit_shell_message(void)
{
	printf(PROMPT_COLOR "🌸 Leaving minishell 🌸\n" RESET);
	printf(P_ORCHID_3 " ... Bye Bye! 👋 \n" RESET);
}

static void	shell_loop(t_shell *shell)
{
	char	*line;

	print_ansix();
	while (1)
	{
		setup_signals();
		line = readline(PROMPT);
		check_signals(shell);
		if (line == NULL)
		{
			close_all_fds();
			exit_shell_message();
			break ;
		}
		if (line[0] != '\0')
			process_line(shell, line);
		core_cleanup_loop(shell);
		free(line);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argv;
	if (argc != 1)
	{
		ft_putendl_fd("Error: Minishell takes no arguments", 2);
		return (1);
	}
	ft_bzero(&shell, sizeof(t_shell));
	core_init_shell(&shell, envp);
	shell_loop(&shell);
	core_cleanup_all(&shell);
	return (shell.exit_code);
}
