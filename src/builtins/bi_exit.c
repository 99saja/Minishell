/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 10:05:12 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:38:59 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_sign(char *s, int *i, int *sign)
{
	*sign = 1;
	if (s[*i] == '-' || s[*i] == '+')
	{
		if (s[*i] == '-')
			*sign = -1;
		(*i)++;
	}
	if (!s[*i])
		return (0);
	return (1);
}

static int	check_numeric_overflow(char *s, long long *res)
{
	int					i;
	int					sign;
	unsigned long long	val;

	i = 0;
	val = 0;
	if (!get_sign(s, &i, &sign))
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		val = (val * 10) + (s[i] - '0');
		if ((sign == 1 && val > 9223372036854775807ULL)
			|| (sign == -1 && val > 9223372036854775808ULL))
			return (0);
		i++;
	}
	if (sign == -1)
		*res = -(long long)val;
	else
		*res = (long long)val;
	return (1);
}

static int	parse_exit_arg(t_shell *shell, char **args)
{
	long long	exit_val;

	if (!check_numeric_overflow(args[1], &exit_val))
	{
		ft_putstr_fd(RED, 2);
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putendl_fd(": numeric argument required", 2);
		ft_putstr_fd(RESET, 2);
		shell->exit_code = 2;
		return (1);
	}
	if (args[2])
	{
		ft_putstr_fd(RED, 2);
		ft_putendl_fd("minishell: exit: too many arguments", 2);
		ft_putstr_fd(RESET, 2);
		shell->exit_code = 1;
		return (0);
	}
	shell->exit_code = (unsigned char)(exit_val % 256);
	return (1);
}

void	bi_exit(t_shell *shell, char **args)
{
	if (isatty(STDIN_FILENO))
		ft_putendl_fd("exit", 2);
	if (args[1] && !parse_exit_arg(shell, args))
		return ;
	core_cleanup_all(shell);
	exit(shell->exit_code);
}
