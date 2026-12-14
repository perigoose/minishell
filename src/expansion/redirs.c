#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

// Replace redir->file with variable-expanded value
static void expand_variables_in_file(redir_t* redir, sh_t* sh) {
    char* expanded;

    expanded = expander(redir->file, sh);
    free(redir->file);
    redir->file = expanded;
}

// Replace redir->file with matched filename (error if multiple)
static int expand_wildcards_in_file(redir_t* redir, sh_t* sh) {
    char** matches;
    int len;

    matches = get_wildcard_matches(redir->file);
    len = ft_arrlen(matches);
    if (len > 1) {
        ft_arrfree(matches);
        err_redir_ambiguous(redir, sh);
        return 0;
    }
    if (len == 1) {
        free(redir->file);
        redir->file = xstrdup(matches[0]);
    }
    ft_arrfree(matches);
    return 1;
}

// Expand variables and wildcards in redir->file
int expand_redir_file(redir_t* redir, sh_t* sh) {
    expand_variables_in_file(redir, sh);
    return expand_wildcards_in_file(redir, sh);
}
