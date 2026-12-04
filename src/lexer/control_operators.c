#include "minishell.h"

int try_pipe(char** line, token_t* token) {
    if (**line == '|' && *(*line + 1) != '|') {
        token->type = PIPE;
        token->content = xstrdup("|");
        (*line)++;
        return 1;
    }
    return 0;
}

int try_or(char** line, token_t* token) {
    if (**line == '|' && *(*line + 1) == '|') {
        token->type = OR;
        token->content = xstrdup("||");
        *line += 2;
        return 1;
    }
    return 0;
}

int try_and(char** line, token_t* token) {
    if (**line == '&' && *(*line + 1) == '&') {
        token->type = AND;
        token->content = xstrdup("&&");
        *line += 2;
        return 1;
    }
    if (**line == '&') {
        token->type = INVALID;
        token->content = xstrdup("&");
        (*line)++;
        return 1;
    }
    return 0;
}

int try_paren(char** line, token_t* token) {
    if (**line == '(') {
        token->type = LEFT_PAREN;
        token->content = xstrdup("(");
        (*line)++;
        return 1;
    }
    if (**line == ')') {
        token->type = RIGHT_PAREN;
        token->content = xstrdup(")");
        (*line)++;
        return 1;
    }
    return 0;
}
