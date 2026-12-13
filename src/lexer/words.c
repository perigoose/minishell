#include "minishell.h"

static void lex_quoted_segment(char** line, token_t* token) {
    char quote;
    char* end;
    char* str;

    quote = *(*line)++;
    end = ft_strchr(*line, quote);
    if (!end) {
        token->type = INVALID;
        token->content = xchrtostr(quote);
        return;
    }
    str = xsubstr(*line, 0, end - *line);
    if (quote == '\'') {
        add_segment_back(&token->segments, new_segment(str, SINGLE_QUOTED));
    } else {
        add_segment_back(&token->segments, new_segment(str, DOUBLE_QUOTED));
    }
    free(str);
    *line = end + 1;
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
