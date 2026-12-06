/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex_path_finder.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 10:01:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 15:30:18 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*try_paths(char **dirs, char *cmd)
{
	int		i;
	char	*tmp;

	i = 0;
	if (!dirs || !cmd)
		return (NULL);
	while (dirs[i])
	{
		tmp = ut_strjoin_path(dirs[i], cmd);
		if (!tmp)
		{
			i++;
			continue ;
		}
		if (access(tmp, X_OK) == 0)
			return (tmp);
		free(tmp);
		i++;
	}
	return (NULL);
}

static char	*search_in_path(char *cmd, char **envp)
{
	int		i;
	char	**dirs;
	char	*result;

	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) != 0)
		{
			i++;
			continue ;
		}
		dirs = ft_split(envp[i] + 5, ':');
		if (!dirs)
			return (NULL);
		result = try_paths(dirs, cmd);
		ut_free_tab(dirs);
		return (result);
	}
	return (NULL);
}

char	*ex_find_path(char *cmd, char **env)
{
	struct stat	st;
	char		*path;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	path = search_in_path(cmd, env);
	if (path)
		return (path);
	if (stat(cmd, &st) == 0 && (st.st_mode & S_IFMT) != S_IFDIR
		&& access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	return (NULL);
}
