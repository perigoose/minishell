/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:07:25 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/21 13:48:14 by sthirry          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"

# include "stdio.h"
// macro FILE needed by brew readline on macOS

# include <stdlib.h>
// get_env

# include "readline/readline.h"
// readline

# include "readline/history.h"
// add_history

typedef struct s_env
{
	char			*key;		//variable name(PATH, HOME)
	char			*value;		//value (/usr/bin)
	int				exported;		//whether execve considers it
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env	*env;		//linked list of environment variables
	int		last_status;		//for $?, updates after every command
	int		running;		//basically a bool to exit
}	t_shell;

void	parse_line(char *line);
t_env	*env_init(char **envp);

#endif
