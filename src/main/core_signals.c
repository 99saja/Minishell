/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_signals.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 09:26:58 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:40:41 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_sigint_interactive(int sig)
{
	g_signal_status = sig;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	handle_sigint_child(int sig)
{
	g_signal_status = sig;
	write(1, "\n", 1);
}

static void	handle_sigint_continuation(int sig)
{
	g_signal_status = sig;
	write(1, "\n", 1);
	close(STDIN_FILENO);
}

void	setup_signals_continuation(void)
{
	struct sigaction	sa;

	sa.sa_handler = handle_sigint_continuation;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
}

void	setup_signals(void)
{
	struct sigaction	sa;
	struct termios		term;

	sa.sa_handler = handle_sigint_interactive;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
	if (tcgetattr(STDIN_FILENO, &term) == 0)
	{
		term.c_lflag &= ~ECHOCTL;
		tcsetattr(STDIN_FILENO, TCSANOW, &term);
	}
}
