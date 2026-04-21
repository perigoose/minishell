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
# ifdef __APPLE__
#  include <stdio.h>
# endif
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
# define FAILURE	0
# define SUCCESS	1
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
	WORD,			// ls, -la, file.txt
	PIPE,			// |
	AND,			// &&
	OR,				// ||
	LEFT_PAREN,		// (
	RIGHT_PAREN,	// )
	REDIR_IN,		// <
	REDIR_OUT,		// >
	HEREDOC,		// <<
	APPEND,			// >>
	INVALID
}	t_token_type;

typedef enum e_quote_type
{
	UNQUOTED,
	SINGLE_QUOTED,
	DOUBLE_QUOTED,
}	t_quote_type;

// A segment is a part of a word (e.g. 'hello'1"world"2)
// Several segments form a word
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
	int				heredoc_fd;
	int				is_eof_quoted;
	struct s_redir	*next;
}	t_redir;

// Commands (= leaves)
typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	t_segment		**seg_array;
}	t_cmd;

// Nodes are:
// 		- operators -> branches (&&, ||, |)
// 		- or commands -> leaves
//
//       &&
//      /  \
//    ls    |
//         / \
//      cat   grep
//
typedef struct s_node
{
	t_node_type		type;
	struct s_node	*left;
	struct s_node	*right;
	t_cmd			*cmd;
}	t_node;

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

typedef struct s_shell
{
	t_env		*env;
	char		*prompt;
	t_node		*ast_root;
	int			is_running;
	int			exit_status;
	int			line_number;
	int			is_interactive;
}	t_shell;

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

// words.c
int				add_word_to_cmd(t_cmd *cmd, t_token **token);

/* **************** */
/*     builtins     */
/* **************** */

// cd.c
int				my_cd(t_cmd *cmd, t_shell *shell);

// echo.c
int				my_echo(char **argv);

// env.c
int				my_env(t_shell *shell);

// exit.c
int				my_exit(char **argv, t_shell *shell);

// export.c
int				is_valid_identifier(char *str);
int				my_export(char **argv, t_shell *shell);

// export_utils.c
int				print_export(t_shell *shell);

// pwd.c
int				my_pwd(void);

// unset.c
int				my_unset(char **argv, t_shell *shell);

/* *********** */
/*     env     */
/* *********** */

// init.c
t_env			*new_env_var(char *key, char *value, int is_exported);
void			add_env_var_back(t_env **env, t_env *new);
t_env			*init_env(char **envp);
void			set_env_var(t_env **env, char *key, char *value, int exported);

// prompt.c
void			build_prompt(t_shell *shell);

// utils.c
t_env			*get_env_var(t_env *env, char *var);
char			*get_env_var_value(t_env *env, char *var);
char			**env_list_to_array(t_env *env);
void			remove_env_var(t_env **env, char *var);

/* ************** */
/*     errors     */
/* ************** */

// cd.c
void			*err_cd_null_directory(t_shell *shell);
int				err_cd_todo_find_a_better_name(char **argv, t_shell *shell);
int				err_cd_too_many_arguments(t_shell *shell);
int				err_cd_home_not_set(t_shell *shell);
int				err_cd_oldpwd_not_set(t_shell *shell);

// cmd.c
int				err_cmd_is_dir(char *cmd_name, t_shell *shell);
int				err_cmd_no_permission(char *cmd_name, t_shell *shell);
int				err_cmd_no_such_file(char *cmd_name, t_shell *shell);
int				err_cmd_not_found(char *cmd_name, t_shell *shell);

// errors.c
void			print_mish_error_prefix(t_shell *shell);
int				err_heredoc_tmp(t_shell *shell);
int				err_export_invalid_identifier(char *arg, t_shell *shell);
int				err_perror(char *prefix, t_shell *shell);

// exit.c
int				err_exit_numeric_argument(char *arg, t_shell *shell);
int				err_exit_too_many_arguments(t_shell *shell);

// redirs.c
int				err_redir_ambiguous(t_redir *redir, char **matches, t_shell *shell);
int				err_redir_dup2(t_shell *shell);
int				err_redir_fd_issue(t_redir *redir, t_shell *shell);

// syntax.c
int				err_syntax(t_token *token, char *line, t_shell *shell);
int				err_syntax_invalid_token(t_token *token, t_shell *shell);
int				err_syntax_paren_usage(t_shell *shell);

/* *************** */
/*     execute     */
/* *************** */

// exec_and_or.c
int				exec_and(t_node *node, t_shell *shell);
int				exec_or(t_node *node, t_shell *shell);

// exec_builtins.c
int				is_builtin(char *cmd_name);
int				exec_builtin_parent(t_cmd *cmd, t_shell *shell);

// exec_cmd.c
int				exec_cmd(t_node *node, t_shell *shell);

// exec_node.c
int				exec_node(t_node *node, t_shell *shell);

// exec_pipeline.c
int				exec_pipeline(t_node *node, t_shell *shell);

// exec_pure_assignment.c
int				exec_pure_assignment(t_cmd *cmd, t_shell *shell);
int				is_pure_assignment(t_cmd *cmd);

// executor_child.c
int				executor_child(t_cmd *cmd, t_shell *shell);

// redirs.c
int				handle_redirections(t_redir *redirs, t_shell *shell);

/* ***************** */
/*     expansion     */
/* ***************** */

// variables_expansion.c
void			expand_argv(t_cmd *cmd, t_shell *shell);
char			*expand_raw(char *str, t_shell *shell);

// wildcards_dir.c
char			**get_wildcard_matches(char *pattern);

// wildcards_expansion.c
void			expand_wildcards_in_cmd(t_cmd *cmd);

// wildcards_match.c
int				match_pattern(char *pattern, char *str);

// wildcards_quotes.c
void			decode_stars(char *str);
void			encode_quoted_stars(t_segment *segment);

/* ************ */
/*     free     */
/* ************ */

// free.c
void			free_array(char **array);
void			free_env(t_env *env);
void			free_tokens(t_token *tokens);
void			free_ast(t_node *node);

// free_cmd.c
void			free_segments(t_segment *segments);
void			free_cmd(t_cmd *cmd);

/* *************** */
/*     heredoc     */
/* *************** */

// heredoc.c
int				collect_heredocs(t_node *ast, t_shell *shell);

/* ************* */
/*     lexer     */
/* ************* */

// control_operators.c
int				try_pipe(char **line, t_token *token);
int				try_or(char **line, t_token *token);
int				try_and(char **line, t_token *token);
int				try_paren(char **line, t_token *token);

// lexer.c
t_token			*lexer(char *line);

// redir.c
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
void			lex_word(char **line, t_token *new);

/* ************ */
/*     REPL     */
/* ************ */

// repl.c
void			shell_repl(t_shell *shell);

// utils.c
void			init_minishell(t_shell *shell, char **envp);
char			*read_line_interactive(t_shell *shell);
char			*read_line_non_interactive(void);
void			update_exit_status_with_signal(t_shell *shell);

/* ************* */
/*     Other     */
/* ************* */

// signals.c
int				handle_child_status(int status);
void			sig_sigint_ignore(void);
void			sig_sigquit_ignore(void);
void			sig_sigint_shell(void);
void			sig_sigint_default(void);
void			sig_sigquit_default(void);
void			sig_setup_parent_signals(void);
void			sig_setup_child_signals(void);

// syntax.c
int				syntax_check(t_token *tokens, char *line, t_shell *shell);

// test_utils.c
void			print_tokens(t_token *tokens);
const char		*get_token_name(int type);
const char		*get_node_name(int type);

// utils.c
char			*ft_char_to_str(char c);
int				ft_arrlen(char **arr);
char			**join_arrays(char **arr1, char **arr2);

#endif
