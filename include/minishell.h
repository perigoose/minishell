/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:07:25 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/27 12:43:34 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"

# include "stdio.h"
// macro FILE needed by brew readline on macOS

# include <stdlib.h>

# include "readline/readline.h"

# include "readline/history.h"

typedef struct s_env
{
	char			*key;		// variable name(PATH, HOME)
	char			*value;		// value (/usr/bin)
	int				exported;	// whether execve considers it
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env	*env;			// linked list of environment variables
	int		last_status;	// for $?, updates after every command
	int		running;		// basically a bool to exit
}	t_shell;

typedef enum e_node_type
{
	AND,
	OR,
	CMD,
}	t_node_type;

typedef struct s_cmd
{
	char			**argv;	// ['echo', '-n', 'lucas', 'test', NULL]
	char			*path;	// '/bin/ls'
	int				fd_in;	// for < redirections
	int				fd_out;	// for > redirections
	struct s_cmd	*next;	// next command (after pipe ?)
}	t_cmd;

typedef struct s_ast
{
	t_node_type		type;
	struct s_ast	*left;
	struct s_ast	*right;
	t_cmd			*payload;
}	t_ast;

// FUNCTION DECLARATIONS

// env_init.c
t_env	*env_init(char **envp);

// prompt.c
char	*set_prompt(t_env *env);

#endif
