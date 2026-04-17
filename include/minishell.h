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
	char			**argv;	// ['echo', '-n', NULL]
	t_redir			*redirs;
	t_segment		**segment_array;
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

// ast/branches.c
t_node			*parser(t_token **token);
t_node			*parse_parentheses(t_token **token);
t_node			*parse_pipeline(t_token **token);

// ast/leaves.c
t_node			*parse_simple_cmd(t_token **token);

// ast/redirs.c
int				handle_redir_token(t_cmd *cmd, t_token **token);
int				is_single_quoted(t_segment *segments);

// ast/utils.c
int				is_ctrl_op(int type);
int				is_ctrl_op_or_rparen(int type);
int				is_redir_token(int type);
t_node			*new_node(t_node_type type);

// ast/words.c
int				handle_word_or_quoted_or_left_paren_token(t_cmd *cmd, t_token **token);

/* **************** */
/*     builtins     */
/* **************** */

// builtins/builtin_cd.c
int				builtin_cd(t_shell *shell, t_cmd *cmd);

// builtins/builtin_echo.c
int				builtin_echo(char **argv);

// builtins/builtin_env.c
int				builtin_env(t_shell *shell);

// builtins/builtin_exit.c
int				builtin_exit(t_shell *shell, char **argv);

// builtins/builtin_export.c
int				is_valid_identifier(char *str);
int				builtin_export(t_shell *shell, char **argv);

// builtins/builtin_export_utils.c
int				print_export(t_shell *shell);

// builtins/builtin_pwd.c
int				builtin_pwd(void);

// builtins/builtin_unset.c
int				builtin_unset(t_shell *shell, char **argv);

/* *********** */
/*     env     */
/* *********** */

// env/init.c
t_env			*new_env_var(char *key, char *value, int is_exported);
void			add_env_var_back(t_env **env, t_env *new);
t_env			*init_env(char **envp);
void			set_env_var(t_env **env, char *key, char *value, int exported);

// env/prompt.c
void			build_prompt(t_shell *shell);

// env/utils.c
t_env			*get_env_var(t_env *env, char *var);
char			*get_env_var_value(t_env *env, char *var);
char			**env_list_to_array(t_env *env);
void			remove_env_var(t_env **env, char *var);

/* ************** */
/*     errors     */
/* ************** */

// errors/builtin_exit_errors.c
int				err_exit_numeric_argument(char *arg, t_shell *shell);
int				err_exit_too_many_arguments(t_shell *shell);

// errors/builtin_cd_errors.c
int				err_cd_too_many_arguments(t_shell *shell);
int				err_cd_perror(char **argv, t_shell *shell);
void			*err_cd_null_directory(t_shell *shell);

// errors/cmd_errors.c
int				err_cmd_no_permission(char *cmd_name, t_shell *shell);
int				err_cmd_no_such_file(char *cmd_name, t_shell *shell);
int				err_cmd_is_dir(char *cmd_name, t_shell *shell);
int				err_cmd_not_found(char *cmd_name, t_shell *shell);

// errors/errors.c
int				err_syntax_invalid_token(t_token *token, t_shell *shell);
int				err_syntax_parens_usage(t_shell *shell);
void			print_error_prefix(t_shell *shell);
int				err_syntax(t_token *token, char *line, t_shell *shell) ;
int				err_heredoc_tmp(t_shell *shell);

/* *************** */
/*     execute     */
/* *************** */

// execute/dispatch.c
int				execute_node(t_node *node, t_shell *shell);

// execute/exec_and_or.c
int				exec_and(t_node *node, t_shell *shell);
int				exec_or(t_node *node, t_shell *shell);

// execute/exec_builtins.c
int				is_builtin(char *cmd_name);
int				exec_builtin_parent(t_cmd *cmd, t_shell *shell);

// execute/exec_command.c
int				exec_command(t_node *node, t_shell *shell);

// execute/exec_pipeline.c
int				exec_pipeline(t_node *node, t_shell *shell);

// execute/executor.c
int				executor_child(t_cmd *cmd, t_shell *shell);

// execute/redirections.c
int				handle_redirections(t_redir *redirs, t_shell *shell);

// execute/redirections_errors.c
int				err_redir_fd_issue(t_redir *redir, t_shell *shell);
int				err_redir_dup2(t_shell *shell);
int				err_redir_ambiguous(t_redir *redir, char **matches, t_shell *shell);

// execute/assign.c
void			exec_pure_assignements(t_cmd *cmd, t_shell *shell);
int				is_pure_assignement(t_cmd *cmd);

/* ***************** */
/*     expansion     */
/* ***************** */

// expansion/variables_expansion.c
void			expand_argv(t_cmd *cmd, t_shell *shell);
char			*expand_raw(char *str, t_shell *shell);

// expansion/variables_expansion_utils.c
int	was_quoted(t_cmd *cmd, int i);

// expansion/wildcards_dir.c
char			**get_wildcard_matches(char *pattern);

// expansion/wildcards_expansion.c
void			expand_wildcards_in_cmd(t_cmd *cmd);

// expansion/wildcards_match.c
int				match_pattern(char *pattern, char *str);

// expansion/wildcards_quotes.c
void			decode_stars(char *str);
void			encode_quoted_stars(t_segment *segment);

// expansion/wildcards_redir.c
int    			expand_redir_wildcards(t_redir *redir, t_shell *shell);

/* ************ */
/*     free     */
/* ************ */

// free/free.c
void			free_array(char **array);
void			free_env(t_env *env);
void			free_tokens(t_token *tokens);
void			free_ast(t_node *node);

// free/free_cmd.c
void			free_segments(t_segment *segments);
void			free_cmd(t_cmd *cmd);

/* *************** */
/*     heredoc     */
/* *************** */

// heredoc/heredoc.c
int				collect_heredocs(t_node *ast, t_shell *shell);

/* ************* */
/*     lexer     */
/* ************* */

// lexer/control_operators.c
int			try_pipe(char **line, t_token *token);
int			try_or(char **line, t_token *token);
int			try_and(char **line, t_token *token);
int			try_paren(char **line, t_token *token);

// lexer/lexer.c
t_token			*lexer(char *line);

// lexer/redir_operators.c
int			try_redir_in(char **line, t_token *token);
int			try_heredoc(char **line, t_token *token);
int			try_redir_out(char **line, t_token *token);
int			try_append(char **line, t_token *token);

// lexer/segments.c
void			add_segment_back(t_segment **segments, t_segment *new);
t_segment		*new_segment(char *str, t_quote_type quote_type);
char			*join_segments(t_segment *segments);

// lexer/words.c
void			lex_word(char **line, t_token *new);

/* ************ */
/*     REPL     */
/* ************ */

// repl/repl.c
void			shell_repl(t_shell *shell);

// repl/utils.c
void			init_minishell(t_shell *shell, char **envp);
char			*read_line_interactive(t_shell *shell);
char			*read_line_non_interactive(void);
void			update_exit_status_with_signal(t_shell *shell);

/* ************* */
/*     Other     */
/* ************* */

// syntax.c
int				syntax_check(t_token *tokens, char *line, t_shell *shell);

// signals.c
int				handle_child_status(int status);
void			sig_sigint_ignore(void);
void			sig_sigquit_ignore(void);
void			sig_sigint_shell(void);
void			sig_sigint_default(void);
void			sig_sigquit_default(void);
void			sig_setup_parent_signals(void);
void			sig_setup_child_signals(void);

// test_utils.c
void			print_tokens(t_token *tokens);
const char		*get_token_name(int type);
const char		*get_node_name(int type);

// utils.c
char			*ft_char_to_str(char c);
int			    ft_arrlen(char **arr);
char			**join_arrays(char **arr1, char **arr2);

#endif
