#include "libft.h"
#include "minishell.h"

int try_unsupported_fd(char** line, token_t* token) {
    int n;

    n = 0;
    while (ft_isdigit((*line)[n])) {
        n++;
    }
    if (n == 0 || ((*line)[n] != '<' && (*line)[n] != '>')) {
        return 0;
    }
    if (n == 1 && (**line - '0') <= 2) {
        return 0;
    }
    token->type = INVALID;
    token->content = xsubstr(*line, 0, n);
    *line += n;
    return 1;
}

int try_heredoc(char** line, token_t* token) {
    if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) == '<') {
        token->type = HEREDOC;
        token->content = xstrdup("<<");
        token->fd = **line - '0';
        *line += 3;
        return 1;
    }
    if (**line == '<' && *(*line + 1) == '<') {
        token->type = HEREDOC;
        token->content = xstrdup("<<");
        *line += 2;
        return 1;
    }
    return 0;
}

int try_redir_in(char** line, token_t* token) {
    if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) != '<') {
        token->type = REDIR_IN;
        token->content = xstrdup("<");
        token->fd = **line - '0';
        *line += 2;
        return 1;
    }
    if (**line == '<' && *(*line + 1) != '<') {
        token->type = REDIR_IN;
        token->content = xstrdup("<");
        (*line)++;
        return 1;
    }
    return 0;
}

int try_append(char** line, token_t* token) {
    if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) == '>') {
        token->type = APPEND;
        token->content = xstrdup(">>");
        token->fd = **line - '0';
        *line += 3;
        return 1;
    }
    if (**line == '>' && *(*line + 1) == '>') {
        token->type = APPEND;
        token->content = xstrdup(">>");
        *line += 2;
        return 1;
    }
    return 0;
}

int try_redir_out(char** line, token_t* token) {
    if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) != '>') {
        token->type = REDIR_OUT;
        token->content = xstrdup(">");
        token->fd = **line - '0';
        *line += 2;
        return 1;
    }
    if (**line == '>' && *(*line + 1) != '>') {
        token->type = REDIR_OUT;
        token->content = xstrdup(">");
        (*line)++;
        return 1;
    }
    return 0;
}
