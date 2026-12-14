#include <stdlib.h>

#include "libft.h"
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
    char* start;
    char* str;

    start = *line;
    while (**line && !ft_isinset(**line, "<>|&() \t'\"")) {
        if (**line == ';' || **line == '\\') {
            token->type = INVALID;
            token->content = xchrtostr(*(*line)++);
            return;
        }
        (*line)++;
    }
    str = xsubstr(start, 0, *line - start);
    add_segment_back(&token->segments, new_segment(str, UNQUOTED));
    free(str);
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
