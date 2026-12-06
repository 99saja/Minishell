/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 10:46:51 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/15 13:38:09 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_IN,
	TOKEN_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC
}	t_ttype;

typedef struct s_redir
{
	char			*file;
	t_ttype			type;
	int				quoted;
	struct s_redir	*next;
}	t_redir;

typedef struct s_token
{
	char			*value;
	int				quoted;
	t_ttype			type;
	struct s_token	*next;
}	t_token;

typedef struct s_cmd
{
	char			**args;
	t_redir			*redirs;
	int				fd_in;
	int				fd_out;
	pid_t			pid;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env	*env_list;
	t_cmd	*cmd_list;
	char	**env_arr;
	char	*name;
	int		exit_code;
	int		saved_stdout;
	int		saved_stdin;
}	t_shell;

typedef struct s_expand
{
	int			in_sq;
	int			in_dq;
	t_shell		*shell;
}	t_expand;

#endif
