/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 16:36:21 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/29 18:03:21 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/* LIBRARIES */

# include "libft.h"
# include <stdio.h> // macro FILE needed by brew readline on macOS
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>

/* MACROS */

// Buffer sizes
# define MAX_TOKEN_SIZE	1024

/* STRUCTS */

typedef struct s_env
{
	char			*key;		// variable name(PATH, HOME)
	char			*value;		// value (/usr/bin)
	int				exported;	// whether execve considers it
	struct s_env	*next;
}	t_env;

typedef enum e_token_type
{
	WORD,			// ls, -la, file.txt
	SINGLE_QUOTED,	// 'single-quoted word'
	DOUBLE_QUOTED,	// "double-quoted word"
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

typedef enum e_node_type
{
	N_CMD,
	N_PIPE,
	N_AND,
	N_OR,
	N_GROUP,
	N_REDIR
}	t_node_type;

typedef struct s_token
{
	t_token_type	type;
	char			*content;
	struct s_token	*next;
}	t_token;

typedef struct s_shell
{
	char	*prompt;
	t_env	*env;			// linked list of environment variables
	int		exit_status;	// for $?, updates after every command.
	int		running;		// basically a bool to exit
	// t_node		*ast_root;
	// t_exec		exec;
	// pid_t		shell_pid;
	// pid_t		last_background_pid;
	// t_builtin	builtins;
	// t_extras		extras;
	// int			history_fd;
	// int			mode;
	// bool			error_state;
}	t_shell;

// typedef struct s_cmd
// {
// 	char			**argv;	// ['echo', '-n', 'lucas', 'test', NULL]
// 	char			*path;	// '/bin/ls'
// 	int				fd_in;	// for < redirections
// 	int				fd_out;	// for > redirections
// 	struct s_cmd	*next;	// next command (after pipe ?)
// }	t_cmd;

typedef struct s_ast
{
	t_token_type	type;
	struct s_ast	*left;
	struct s_ast	*right;
	char			*cmd;
	// t_cmd			*payload;
}	t_ast;

/* FUNCTION DECLARATIONS */

// env_init.c
t_env	*env_init(char **envp);

// prompt.c
void	set_prompt(t_shell *ctx);

// lexer.c
t_token	*lexer(char *line);

#endif

