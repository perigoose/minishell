/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 16:36:21 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 15:53:23 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/* ***************** */
/*     LIBRARIES     */
/* ***************** */

# include "libft.h"
# include <dirent.h>
# include <fcntl.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>

/* ************** */
/*     MACROS     */
/* ************** */

# define LLONG_MAX	9223372036854775807LL
# define BUF_SIZE	4096
# define WILDCARD_CASE_SENSITIVE 0
# ifdef __APPLE__
#  define PATH_MAX 	1024
# elif __linux__
#  define PATH_MAX 	4096
# else
#  error "Unsupported OS"
# endif

/* *************** */
/*     SIGNALS     */
/* *************** */

extern volatile sig_atomic_t	g_signal;

/* ************************** */
/*     STRUCTURES (LEXER)     */
/* ************************** */

typedef enum e_token_type
{
	WORD,
	PIPE,
	AND,
	OR,
	LEFT_PAREN,
	RIGHT_PAREN,
	REDIR_IN,
	REDIR_OUT,
	HEREDOC,
	APPEND,
	INVALID
}	t_token_type;

typedef enum e_quote_type
{
	UNQUOTED,
	SINGLE_QUOTED,
	DOUBLE_QUOTED,
}	t_quote_type;

// A segment is a part of a word (e.g. 'hello'1"world"2)
typedef struct s_segment
{
	char				*str;
	t_quote_type		quote_type;
	struct s_segment	*next;

}	t_segment;

typedef struct s_token
{
	t_token_type		type;
	int					fd;
	char				*content;
	t_segment			*segments;
	struct s_token		*next;
}	t_token;

/* ************************ */
/*     STRUCTURES (AST)     */
/* ************************ */

typedef enum e_node_type
{
	NODE_CMD,
	NODE_PIPE,
	NODE_AND,
	NODE_OR,
}	t_node_type;

typedef struct s_redir
{
	t_token_type	type;
	int				fd_org;
	char			*file;
	int				hdc_fd;
	int				is_eof_quoted;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char			**argv;
	char			**assigns;
	t_redir			*redirs;
	t_segment		**seg_array;
}	t_cmd;

// Nodes are:
// 	- operators -> branches (&&, ||, |)
// 	- or commands -> leaves
typedef struct s_node
{
	t_node_type		type;
	struct s_node	*left;
	struct s_node	*right;
	t_cmd			*cmd;
}	t_node;

/* ************************* */
/*     STRUCTURES (PIPE)     */
/* ************************* */

typedef struct s_pipe_ctx
{
	t_list	*head;
	t_list	*cmd;
	int		prev_read;
	int		fd[2];
}	t_pipe_ctx;

/* **************************** */
/*     STRUCTURES (HEREDOC)     */
/* **************************** */

typedef struct s_hdc_ctx
{
	t_redir	*redir;
	int		wfd;
	int		rfd;
	int		cnt_fd[2];
}	t_hdc_ctx;

/* ************************** */
/*     STRUCTURES (SHELL)     */
/* ************************** */

typedef struct s_env
{
	char			*key;
	char			*value;
	int				is_exported;
	struct s_env	*next;
}	t_env;

typedef struct s_sh
{
	t_env		*env;
	char		*prompt;
	t_node		*ast;
	int			is_running;
	int			exit_status;
	int			line_nb;
	int			cmd_line_nb;
	int			is_interactive;
	int			saved_stdin;
	int			lex_syntax_err;
}	t_sh;

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

/* *********** */
/*     ast     */
/* *********** */

// branches.c
t_node			*parser(t_token **token);

// leaves.c
t_node			*parse_cmd(t_token **token);

// redirs.c
int				add_redir_to_cmd(t_cmd *cmd, t_token **token);

// utils.c
t_node			*new_node(t_node_type type);
int				flatten_pipeline_to_list(t_node *node, t_list **cmds);

// words.c
int				add_word_to_cmd(t_cmd *cmd, t_token **token);

/* **************** */
/*     builtins     */
/* **************** */

// cd.c
int				my_cd(t_cmd *cmd, t_sh *sh);

// echo.c
int				my_echo(char **argv);

// env.c
int				my_env(t_sh *sh);

// exit.c
int				my_exit(char **argv, t_sh *sh);

// export.c
int				is_valid_identifier(char *str);
int				my_export(char **argv, t_sh *sh);

// export_print.c
int				print_export(t_sh *sh);

// pwd.c
int				my_pwd(void);

// unset.c
int				my_unset(char **argv, t_sh *sh);

/* *********** */
/*     env     */
/* *********** */

// init.c
int				set_env_var(t_env **env, char *key, char *value, int exported);
int				parse_and_set_env_var(t_env **env, char *var, int is_exported);
t_env			*init_env(char **envp);

// utils.c
t_env			*get_env_var(t_env *env, char *var);
char			*get_env_var_value(t_env *env, char *var);
char			**env_list_to_array(t_env *env);
void			remove_env_var(t_env **env, char *var);
int				cnt_exported_env_var(t_env *env, int include_null_values);

/* ************** */
/*     errors     */
/* ************** */

// cd.c
void			*err_cd_null_directory(t_sh *sh);
int				err_cd_chdir(char **argv, t_sh *sh);
int				err_cd_too_many_arguments(t_sh *sh);
int				err_cd_home_not_set(t_sh *sh);
int				err_cd_oldpwd_not_set(t_sh *sh);

// cmd.c
int				err_cmd_is_dir(char *cmd_name, t_sh *sh);
int				err_cmd_no_permission(char *cmd_name, t_sh *sh);
int				err_cmd_no_such_file(char *cmd_name, t_sh *sh);
int				err_cmd_not_found(char *cmd_name, t_sh *sh);

// errors.c
void			print_mish_error_prefix(t_sh *sh);
int				err_perror(char *s, t_sh *sh);

// exit.c
int				err_exit_numeric_argument(char *arg, t_sh *sh);
int				err_exit_too_many_arguments(t_sh *sh);

// export.c
int				err_export_invalid_identifier(char *arg, t_sh *sh);

// heredoc.c
int				err_heredoc_eof(t_redir *redir, int start_line_nb, t_sh *sh);

// redirs.c
void			err_redir_ambiguous(t_redir *redir, t_sh *sh);
void			err_redir_dup2(t_sh *sh);
void			err_redir_perror(t_redir *redir, t_sh *sh);

// syntax.c
int				err_syntax(t_token *token, char *line, t_sh *sh);
int				err_syntax_invalid_token(t_token *token, t_sh *sh);
int				err_syntax_paren_usage(t_sh *sh);
int				err_syntax_unsupported_fd(t_token *token, t_sh *sh);
int				err_syntax_missing_quote(char quote, t_sh *sh);

/* *************** */
/*     execute     */
/* *************** */

// exec_and_or.c
int				exec_and(t_node *node, t_sh *sh);
int				exec_or(t_node *node, t_sh *sh);

// exec_builtins.c
int				is_builtin(char *cmd_name);
int				exec_builtin_parent(t_cmd *cmd, t_sh *sh);

// exec_cmd.c
int				exec_cmd(t_cmd *cmd, t_sh *sh);

// exec_node.c
int				exec_node(t_node *node, t_sh *sh);

// exec_pipe_child.c
void			exec_pipe_child(t_pipe_ctx *ctx, t_sh *sh);

// exec_pipeline.c
int				exec_pipeline(t_node *node, t_sh *sh);

// assigns.c
int				exec_pure_assign(t_cmd *cmd, t_sh *sh);
int				split_assigns(t_cmd *cmd);
int				apply_assigns_to_env(t_env **env, char **assigns, int exported);

// path_resolve.c
char			*resolve_path(char *cmd, t_env *env);
int				check_exec_access(char *path, char *cmd, t_sh *sh);

// executor_child.c
void			child_exit(char *path, char **envp, t_sh *sh, int status);
void			executor_child(t_cmd *cmd, t_sh *sh);

// redirs.c
int				handle_redirections(t_redir *redirs, t_sh *sh);

/* ***************** */
/*     expansion     */
/* ***************** */

// argv.c
int				expand_argv(t_cmd *cmd, t_sh *sh);

// expander.c
char			*expander(char *str, t_sh *sh);

// redirs.c
int				expand_redir_file(t_redir *redir, t_sh *sh);

/* ************ */
/*     free     */
/* ************ */

// free.c
void			free_env(t_env *env);
void			free_tokens(t_token *tokens);
void			free_ast(t_node *node);
void			free_sh(t_sh *sh);

// free_cmd.c
void			free_segments(t_segment *segments);
void			free_cmd(t_cmd *cmd);

/* *************** */
/*     heredoc     */
/* *************** */

// heredoc.c
int				collect_hdc(t_node *ast, t_sh *sh);

// interactive.c
int				prepare_hdc_interactive(t_redir *redir, t_sh *sh);

// non_interactive.c
int				prepare_hdc_non_interactive(t_redir *redir, t_sh *sh);

// utils.c
int				read_hdc(t_redir *redir, int fd, t_sh *sh, char *(*fn)(void));
int				create_hdc_tempfile(int *write_fd, int *read_fd);

/* ************* */
/*     lexer     */
/* ************* */

// control_operators.c
int				try_pipe(char **line, t_token *token);
int				try_or(char **line, t_token *token);
int				try_and(char **line, t_token *token);
int				try_paren(char **line, t_token *token);

// lexer.c
int				lexer(char *line, t_token **tokens, t_sh *sh);

// redir.c
int				try_unsupported_fd(char **line, t_token *token);
int				try_redir_in(char **line, t_token *token);
int				try_heredoc(char **line, t_token *token);
int				try_redir_out(char **line, t_token *token);
int				try_append(char **line, t_token *token);

// segments.c
void			add_segment_back(t_segment **segments, t_segment *new);
t_segment		*new_segment(char *str, t_quote_type quote_type);
char			*join_segments(t_segment *segments);

// segments_quotes.c
int				is_quoted(t_segment *segments);
int				was_quoted(t_cmd *cmd, int i);

// token_utils.c
int				is_ctrl_op(int type);
int				is_ctrl_op_or_rparen(int type);
int				is_redir(int type);

// words.c
int				lex_word(char **line, t_token *new, t_sh *sh);

/* ************ */
/*     REPL     */
/* ************ */

// process.c
int				process_command_line(char *line, t_sh *sh);

// prompt.c
char			*build_prompt(t_sh *sh);

// read_line.c
char			*read_line_interactive(t_sh *sh);
char			*read_line_non_interactive(void);

// repl.c
void			shell_repl(t_sh *sh);

// utils.c
int				init_shell(t_sh *sh, char **envp);

/* *************** */
/*     signals     */
/* *************** */

// actions.c
void			sig_sigint_ignore(void);
void			sig_sigquit_ignore(void);
void			sig_sigint_default(void);
void			sig_sigquit_default(void);

// child.c
void			sig_setup_hdc_signals(void);
void			sig_setup_child_signals(void);

// signals.c
void			sig_setup_parent_signals(void);
int				handle_child_status(int status);

/* ************** */
/*     syntax     */
/* ************** */

// syntax.c
int				syntax_check(t_token *tokens, char *line, t_sh *sh);

/* ***************** */
/*     wildcards     */
/* ***************** */

// collect.c
char			**get_wildcard_matches(char *pattern);

// dir.c
int				cnt_matches(char *dir, char *base);
int				fill_matches(char *dir, char *base, char **matches, int cnt);

// expansion.c
int				expand_wildcards_in_cmd(t_cmd *cmd);

// match.c
void			sort_matches(char **matches, int cnt);
int				match_pattern(char *pattern, char *str);

// quotes.c
void			decode_stars(char *str);
void			encode_quoted_stars(t_segment *segment);

/* ************* */
/*     Other     */
/* ************* */

// test_utils.c
void			print_tokens(t_token *tokens);
const char		*get_token_name(int type);
const char		*get_node_name(int type);

#endif
