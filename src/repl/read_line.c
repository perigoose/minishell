#include "minishell.h"

char* read_line_interactive(sh_t* sh) {
    char* line;

    sh->prompt = build_prompt(sh);
    if (sh->prompt) {
        line = readline(sh->prompt);
    } else {
        line = readline("mish $ ");
    }
    free(sh->prompt);
    sh->prompt = NULL;
    return line;
}

char* read_line_non_interactive(void) {
    char* line;
    size_t len;

    line = get_next_line(STDIN_FILENO);
    if (!line) {
        return NULL;
    }
    len = ft_strlen(line);
    if (line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
    return line;
}
