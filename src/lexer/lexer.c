#include "minishell.h"

static token_t* new_token(void) {
    token_t* new;

    new = xcalloc(1, sizeof(token_t));
    new->type = -1;
    new->fd = -1;
    return new;
}

static void add_token_back(token_t** tokens, token_t* new) {
    token_t* last;

    if (!*tokens) {
        *tokens = new;
        return;
    }
    last = *tokens;
    while (last->next) {
        last = last->next;
    }
    last->next = new;
}

static int try_operator(char** line, token_t* token) {
    return try_pipe(line, token) || try_or(line, token) || try_and(line, token) ||
           try_heredoc(line, token) || try_redir_in(line, token) || try_append(line, token) ||
           try_redir_out(line, token) || try_paren(line, token);
}

static void lex_one_token(char** line, token_t** tokens) {
    token_t* new;

    new = new_token();
    if (!try_unsupported_fd(line, new) && !try_operator(line, new)) {
        lex_word(line, new);
    }
    add_token_back(tokens, new);
}

void lexer(char* line, token_t** tokens) {
    *tokens = NULL;
    while (*line) {
        if (*line == ' ' || *line == '\t') {
            line++;
            continue;
        }
        if (*line == '#') {
            break;
        }
        lex_one_token(&line, tokens);
    }
}
