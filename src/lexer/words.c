#include "minishell.h"

static void lex_quoted_segment(char** line, token_t* token) {
    char quote;
    quote_type_t qtype;
    int i;
    char buf[BUF_SIZE];

    quote = *(*line)++;
    if (quote == '\'') {
        qtype = SINGLE_QUOTED;
    } else {
        qtype = DOUBLE_QUOTED;
    }
    i = 0;
    while (**line && **line != quote && i <= BUF_SIZE - 2) {
        buf[i++] = *(*line)++;
    }
    if (**line != quote) {
        token->type = INVALID;
        token->content = xchrtostr(quote);
        return;
    }
    (*line)++;
    buf[i] = '\0';
    add_segment_back(&token->segments, new_segment(buf, qtype));
}

static void lex_unquoted_segment(char** line, token_t* token) {
    int i;
    char buf[BUF_SIZE];

    i = 0;
    while (**line && !ft_isinset(**line, "<>|&() \t'\"") && i <= BUF_SIZE - 2) {
        if (**line == ';' || **line == '\\') {
            token->type = INVALID;
            token->content = xchrtostr(*(*line)++);
            return;
        }
        buf[i++] = *(*line)++;
    }
    buf[i] = '\0';
    add_segment_back(&token->segments, new_segment(buf, UNQUOTED));
}

void lex_word(char** line, token_t* token) {
    token->type = WORD;
    while (**line && !ft_isinset(**line, "<>|&() \t")) {
        if (**line == '\'' || **line == '"') {
            lex_quoted_segment(line, token);
        } else {
            lex_unquoted_segment(line, token);
        }
        if (token->type == INVALID) {
            return;
        }
    }
    token->content = join_segments(token->segments);
}
