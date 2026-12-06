/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 13:05:30 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/17 17:33:38 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/* Standard Libraries */
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <termios.h>
# include <sys/wait.h>
# include <signal.h>
# include <errno.h>
# include <string.h>
# include <sys/stat.h>

/* External Libraries */
# include <readline/readline.h>
# include <readline/history.h>

/* Project Headers */
# include "libft.h"
# include "structs.h"

/* ---------- Color Definitions ---------- */
# define RED          "\001\033[31m\002"
# define LIGHT_PINK   "\001\033[38;5;224m\002"
# define ROSE         "\001\033[38;2;209;77;114m\002"
# define BLOSSOM      "\001\033[38;2;255;183;197m\002"
# define PROMPT_COLOR       "\001\033[38;2;255;183;197m\002"
# define P_ORCHID_1   "\001\033[38;5;224m\002"
# define P_ORCHID_2   "\001\033[38;5;217m\002"
# define P_ORCHID_3   "\001\033[38;5;210m\002"
# define P_ORCHID_4   "\001\033[38;5;203m\002"
# define P_ORCHID_5   "\001\033[38;5;197m\002"
# define RESET        "\001\033[0m\002"
# define PROMPT "\001\033[38;2;209;77;114m\002minishell$ \001\033[0m\002"

extern int	g_signal_status;

/* Core */
void	core_init_shell(t_shell *shell, char **envp);
void	setup_signals(void);
void	setup_signals_continuation(void);
void	core_cleanup_all(t_shell *shell);
void	core_cleanup_loop(t_shell *shell);
void	exit_shell_message(void);
void	check_signals(t_shell *shell);
void	process_line(t_shell *shell, char *line);

/* Parsing */
int		get_word_len(char *s);
int		add_token_safe(t_token **head, char *content, t_ttype type);
int		handle_word(char *line, int *i, t_token **head);
int		ps_check_unclosed_quotes(char *line);
char	*append_char(char *res, char c);
void	handle_quotes(char c, int *in_sq, int *in_dq);
int		ps_line_to_cmd(char *line, t_shell *shell);
int		ps_lexer(char *line, t_token **head);
void	ps_expand_tokens(t_token *head, t_shell *shell);
char	*ps_expand_str(char *str, t_shell *shell);
void	ps_trim_quotes(t_token *head);
int		ps_check_syntax(t_token *head);
void	ps_build_cmd_list(t_cmd **cmd_list, t_token *tok);
int		lb_count_args(t_token *tok);
void	lb_handle_redir(t_cmd *cmd, t_token **tok, int *ok);
int		lb_add_word_arg(t_cmd *cmd, t_token **tok, int *i);
t_token	*ps_new_token(char *content, t_ttype type);
void	ps_add_token(t_token **head, t_token *new);
int		ps_is_separator(char c);
void	ps_free_tokens(t_token *head);
void	ps_remove_empty_tokens(t_token **head);
void	ps_prepare_heredocs(t_token *tokens);
int		ps_read_heredoc(char *delimiter);
int		ps_line_is_incomplete(char *line);
int		ps_needs_more(t_token *head);

/* Execution */
int		handle_empty_cmd(t_shell *shell, t_cmd *head);
int		run_one_cmd(t_shell *shell, t_cmd *cmd, int *p_fd, int *prev_read);
void	close_cmd_pipes(t_shell *shell);
void	run_pipeline(t_shell *shell);
int		open_outfile(t_redir *redir);
int		open_infile(t_redir *redir);
int		hd_handle_exit(int status, int *p_fd, t_shell *shell);
void	hd_sigint(int sig);
void	launch_heredoc_child(int *p_fd, char *delim,
			int expand, t_shell *shell);
int		hd_close_and_return(int old_fd, int ret);
void	close_cmd_pipes(t_shell *shell);
int		ex_early_heredoc(t_shell *shell, t_cmd *cmd);
void	ex_execute_cmds(t_shell *shell);
void	ex_simple_builtin(t_shell *shell, t_cmd *cmd);
void	ex_hd_fail(t_shell *shell, t_cmd *curr, int prev_read, int *p_fd);
int		ex_fork_fail(t_shell *shell, t_cmd *curr, int *p_fd, int prev_read);
void	ex_child_process(t_cmd *cmd, t_shell *shell, int *p_fd, int prev_read);
void	ex_parent_process(t_cmd *cmd, int *p_fd, int *prev_read);
int		ex_create_pipe(int *p_fd);
char	*ex_find_path(char *cmd, char **env);
int		ex_handle_redirections(t_cmd *cmd);
void	hd_read_lines(int write_fd, char *delim, int expand, t_shell *shell);
int		hd_end(pid_t pid, int *p_fd, t_cmd *cmd, t_shell *shell);
char	*hd_strip_quotes(char *delim, int *expand);
void	ex_wait_all(t_shell *shell);
void	exit_with_error(const char *cmd, const char *msg,
			int code, t_shell *shell);
int		start_heredoc_process(int *p_fd, char *delim,
			int expand, t_shell *shell);

void	connect_pipes(t_cmd *cmd, int *p_fd, int prev_read);
void	handle_exec_error(t_cmd *cmd, char *name, t_shell *shell);
int		is_ambiguous(t_redir *redir);
int		has_only_redirs(t_cmd *head);
void	free_env_arr(t_shell *shell);
void	split_token_if_needed(t_token **t_ptr);

/* Builtins */
int		is_only_spaces(char *str);
int		is_empty_word(t_token *curr);
int		bi_is_builtin(char *cmd);
void	bi_run_builtin(t_shell *shell, t_cmd *cmd);
void	bi_echo(t_shell *shell, char **args);
void	bi_cd(t_shell *shell, char **args);
void	bi_pwd(t_shell *shell);
void	bi_export(t_shell *shell, char **args);
void	bi_declare(t_shell *shell, char **args);
void	bi_unset(t_shell *shell, char **args);
void	bi_exit(t_shell *shell, char **args);
void	bi_env(t_shell *shell, char **args);
void	bi_sort_strings(char **arr);
int		bi_is_valid_key(char *str);
void	print_one(t_env *node);
void	print_sorted_env(t_shell *shell, int *failure);

/* Env & Utils */
int		count_nodes(t_env *head);
void	env_add_var(t_env **head, char *key, char *val);
void	env_remove_var(t_shell *shell, char *key);
t_env	*env_find_node(t_env *head, char *key);
char	*env_get_val(t_env *head, char *key);
void	env_set_val(t_shell *shell, char *key, char *value);
char	**env_list_to_array(t_env *head);
void	ut_print_error(char *cmd, char *msg);
void	ut_syntax_error(char *token, t_shell *shell);
void	ut_system_error(char *prefix);
void	ut_free_tab(char **tab);
void	ut_free_cmd_list(t_cmd *cmd);
int		ut_strcmp(const char *s1, const char *s2);
char	*ut_strjoin_path(char *s1, char *s2);
int		ut_is_space(char c);
void	print_ansix(void);
void	setup_signals_continuation(void);
void	close_all_fds(void);

#endif