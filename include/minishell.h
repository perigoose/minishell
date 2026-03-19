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

/* ********************************* */
/*             LIBRARIES             */
/* ********************************* */

# include "libft.h"
# include <dirent.h>
# include <fcntl.h>
# include <signal.h>
# include <stdio.h> // macro FILE needed by brew readline on macOS
# include <stdlib.h>
# include <unistd.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>

/* ****************************** */
/*             MACROS             */
/* ****************************** */

# define LLONG_MAX		9223372036854775807LL
# define PATH_MAX		4096					// from yy (check if value makes sense)
# define FAILURE		0
# define SUCCESS		1
# define MAX_TOKEN_SIZE	1024

/* ******************************* */
/*             SIGNALS             */
/* ******************************* */

extern volatile sig_atomic_t	g_signal;

/* *************************************** */
/*             STRUCTS (LEXER)             */
/* *************************************** */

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
}	t_token_type;

typedef enum e_quote_type
{
	UNQUOTED,
	SINGLE_QUOTED,
	DOUBLE_QUOTED,
}	t_quote_type;

typedef struct s_word_segment
{
	char					*str;
	t_quote_type			quote_type;
	struct s_word_segment	*next;

}	t_word_segment;

typedef struct s_token
{
	t_token_type		type;
	char				*content;
	t_word_segment		*segments;
	struct s_token		*next;
}	t_token;

/* ************************************* */
/*             STRUCTS (AST)             */
/* ************************************* */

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
	t_word_segment	**arg_segments;
}	t_cmd;

// Nodes are operators
// They need to have 2 children in the AST (LHS and RHS)
typedef struct s_node
{
	t_node_type		type;
	struct s_node	*left;
	struct s_node	*right;
	t_cmd			*cmd;
}	t_node;

/* *************************************** */
/*             STRUCTS (SHELL)             */
/* *************************************** */

typedef struct s_env
{
	char			*key;
	char			*value;
	int				is_exported;
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	char		*prompt;
	t_env		*env;
	int			exit_status;
	int			running;
	t_node		*ast_root;
	int			is_interactive;
	int			line_number;
}	t_shell;

/* ********************************************* */
/*             FUNCTION DECLARATIONS             */
/* ********************************************* */

/* *************************** */
/*             ast             */
/* *************************** */

// ast/branches.c
t_node			*parse_and_or(t_token **token);
t_node			*parse_parentheses(t_token **token);
t_node			*parse_pipeline(t_token **token);

// ast/leaves.c
t_node			*parse_simple_cmd(t_token **token);

// ast/redirs.c
int				handle_redir_token(t_cmd *cmd, t_token **token);

// ast/utils.c
int				is_control_operator_token(int type);
int				is_redir_token(int type);
int				is_word_or_quoted_token(int type);
t_node			*new_node(t_node_type type);

// ast/words.c
int				handle_word_or_quoted_or_left_paren_token(t_cmd *cmd, t_token **token);

/* ******************************** */
/*             builtins             */
/* ******************************** */

// builtins/builtins_cd.c
int				builtin_cd(t_shell *shell, char **argv);

// builtins/builtins_echo.c
int				builtin_echo(char **argv);

// builtins/builtins_env.c
int				builtin_env(t_shell *shell);

// builtins/builtins_exit.c
int				builtin_exit(t_shell *shell, char **argv);

// builtins/builtins_export.c
int				is_valid_identifier(char *str);
int				builtin_export(t_shell *shell, char **argv);

// builtins/builtin_export_utils.c
int				print_export(t_shell *shell);

// builtins/builtins_pwd.c
int				builtin_pwd(void);

// builtins/builtins_unset.c
int				builtin_unset(t_shell *shell, char **argv);

/* *************************** */
/*             env             */
/* *************************** */

// env/init.c
t_env			*env_new(char *key, char *value, int is_exported);
void			env_add_back(t_env **env, t_env *new);
t_env			*env_init(char **envp);
void			env_clear(t_env *env);
void			env_set(t_env **env, char *key, char *value, int exported);

// env/utils.c
t_env			*get_env_variable(char *var, t_env *env);
char			*get_env_variable_value(char *var, t_env *env);
char			**env_list_to_array(t_env *env);
void			env_remove(t_env **env, char *var);

/* ****************************** */
/*             errors             */
/* ****************************** */

// errors/cmd_errors.c
int				err_cmd_no_permission(char *cmd_name, t_shell *shell);
int				err_cmd_no_such_file(char *cmd_name, t_shell *shell);
int				err_cmd_is_dir(char *cmd_name, t_shell *shell);
int				err_cmd_not_found(char *cmd_name, t_shell *shell);

// errors/builtin_errors.c
int				err_cd_too_many_arguments(t_shell *shell);
int				err_cd_perror(char **argv, t_shell *shell);
void			*err_cd_null_directory(t_shell *shell);

/* ******************************* */
/*             execute             */
/* ******************************* */

// execute/dispatch.c
int				exec_node(t_node *node, t_shell *shell);

// execute/exec_and_or.c
int				exec_and(t_node *node, t_shell *shell);
int				exec_or(t_node *node, t_shell *shell);

// execute/exec_builtins.c
int				is_builtin(char *cmd_name);
int				run_builtin_func(t_cmd *cmd, t_shell *shell);
int				exec_builtin_parent(t_cmd *cmd, t_shell *shell);

// execute/exec_pipeline.c
int				exec_pipeline(t_node *node, t_shell *shell);

// execute/executor.c
// NOTE: Rename exec_child ?
int				exec_simple_command(t_cmd *cmd, t_shell *shell);

// exectue/redirections.c
int				handle_redirections(t_redir *redirs, t_shell *shell);

// execute/assign.c
void			exec_pure_assignements(t_cmd *cmd, t_shell *shell);
int				is_pure_assignement(t_cmd *cmd);

/* ********************************* */
/*             expansion             */
/* ********************************* */

// expansion/variables_expansion.c
void			expand_argv(t_cmd *cmd, t_shell *shell);
char			*expand_raw(char *str, t_shell *shell);

// expansion/wildcards_dir.c
char			**get_wildcard_matches(char *pattern);

// expansion/wildcards_expansion.c
void			expand_wildcards_in_cmd(t_cmd *cmd);

// expansion/wildcards_match.c
int				match_pattern(char *pattern, char *str);

// expansion/wildcards_quotes.c
void			decode_stars(char *str);
void			encode_quoted_stars(t_word_segment *segment);

// expansion/wildcards_redir.c
int    			expand_redir_wildcards(t_redir *redir, t_shell *shell);

/* ***************************** */
/*             lexer             */
/* ***************************** */

// lexer/lexer.c
t_token			*lexer(char *line);

// lexer/utils_basic.c
void			is_pipe(char **line, t_token *new);
void			is_or(char **line, t_token *new);
void			is_and(char **line, t_token *new);
void			is_paren(char **line, t_token *new);

// lexer/utils_redirs.c
void			is_redir_in(char **line, t_token *new);
void			is_heredoc(char **line, t_token *new);
void			is_redir_out(char **line, t_token *new);
void			is_append(char **line, t_token *new);

// lexer/utils_words.c
void			read_word_token(char **line, t_token *new);

// lexer/word_segments.c
char			*join_word_segments(t_word_segment *segments);
void			free_word_segments(t_word_segment *segments);
void			add_word_segment_back(t_word_segment **segments, t_word_segment *new);
t_word_segment	*new_word_segment(char *str, t_quote_type quote_type);

/* **************************** */
/*             REPL             */
/* **************************** */

// repl/repl.c
void			shell_repl(t_shell *shell);

// repl/utils.c
void			init_minishell(t_shell *shell, char **envp);
void			update_exit_status_with_signal(t_shell *shell);
int				err_indefinite_to_update(void);

/* ***************************** */
/*             Other             */
/* ***************************** */

// heredoc.c
int				collect_heredocs(t_node *ast, t_shell *shell);

// prompt.c
void			build_prompt(t_shell *shell);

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
void			free_array(char **array);
int			    ft_arrlen(char **arr);
char			**join_arrays(char **arr1, char **arr2);

#endif
