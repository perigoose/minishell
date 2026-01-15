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
