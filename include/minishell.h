/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:07:25 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/14 18:08:16 by lrussier         ###   ########.fr       */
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

void	parse_line(char *line);

#endif
