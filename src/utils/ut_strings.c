/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ut_strings.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:41:43 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ut_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

char	*ut_strjoin_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*result;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	result = ft_strjoin(tmp, cmd);
	free(tmp);
	return (result);
}

int	ut_is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\r' || c == '\v' || c == '\f');
}

static void	print_ascii(const char **lines)
{
	int	i;

	i = 0;
	while (i < 9)
	{
		if (i == 0)
			printf(P_ORCHID_1);
		else if (i == 1)
			printf(P_ORCHID_2);
		else if (i == 2)
			printf(P_ORCHID_3);
		else if (i == 3)
			printf(P_ORCHID_4);
		else
			printf(P_ORCHID_5);
		printf("%s\n", lines[i]);
		i++;
	}
}

void	print_ansix(void)
{
	static const char	*lines[10];

	lines[0] = ",---.    ,---..-./`) ,---.   .--..-./`)    .-'''-. .---.  "
		".---.     .-''-.    .---.     .---.      ";
	lines[1] = "|    \\  /    |\\ .-.')|    \\  |  |\\ .-.')  / _     \\|   |  "
		"|_ _|   .'_ _   \\   | ,_|     | ,_|      ";
	lines[2] = "|  ,  \\/  ,  |/ `-' \\|  ,  \\ |  |/ `-' \\ (`' )/`--'|   |  "
		"( ' )  / ( ` )   ',-./  )   ,-./  )      ";
	lines[3] = "|  |\\_   /|  | `-'`\"`|  |\\_ \\|  | `-'`\"`(_ o _).   |   '-"
		"({;}_). (_ o _)  |\\  '_ '`) \\  '_ '`)    ";
	lines[4] = "|  _( )_/ |  | .---. |  _( )_\\  | .---.  (_,_). '. |      "
		"(_,_) |  (_,_)___| > (_)  )  > (_)  )    ";
	lines[5] = "| (_ o _) |  | |   | | (_ o _)  | |   | .---.  \\  :| _ _--"
		".   | '  \\   .---.(  .  .-' (  .  .-'    ";
	lines[6] = "|  (_,_)  |  | |   | |  (_,_)\\  | |   | \\    `-'  ||( ' ) "
		"|   |  \\  `-'    / `-'`-'|___`-'`-'|___  ";
	lines[7] = "|  |      |  | |   | |  |    |  | |   |  \\       / (_{;}_)"
		"|   |   \\       /   |        \\|        \\ ";
	lines[8] = "'--'      '--' '---' '--'    '--' '---'   `-...-'  '(_,_) "
		"'---'    `'-..-'    `--------``--------` ";
	lines[9] = NULL;
	print_ascii(lines);
	printf(RESET);
}
