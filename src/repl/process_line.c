#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

static int build_ast(char* line, sh_t* sh) {
    token_t* tokens;
    token_t* cursor;

    lexer(line, &tokens);
    if (!tokens) {
        free(line);
        return 0;
    }
    if (!syntax_check(tokens, line, sh)) {
        free(line);
        free_tokens(tokens);
        return 2;
    }
    free(line);
    cursor = tokens;
    sh->ast = parser(&cursor);
    free_tokens(tokens);
    return -1;
}

static int execute_command(sh_t* sh) {
    int status;

    if (!collect_hdc(sh->ast, sh)) {
        free_ast(sh->ast);
        sh->ast = NULL;
        ft_putstr_fd("\n", 1);
        return 1;
    }
    status = exec_node(sh->ast, sh);
    free_ast(sh->ast);
    sh->ast = NULL;
    return status;
}

int process_command_line(char* line, sh_t* sh) {
    int status;

    status = build_ast(line, sh);
    if (status != -1) {
        return status;
    }
    return execute_command(sh);
}
