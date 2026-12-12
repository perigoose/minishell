#include "minishell.h"

static void init_fd_org(redir_t* redir, token_t* token) {
    if (redir->type == REDIR_IN || redir->type == HEREDOC) {
        redir->fd_org = 0;
    }
    if (redir->type == REDIR_OUT || redir->type == APPEND) {
        redir->fd_org = 1;
    }
    if (token->fd >= 0) {
        redir->fd_org = token->fd;
    }
}

static redir_t* new_redir(token_t* token) {
    redir_t* redir;

    redir = xcalloc(1, sizeof(redir_t));
    redir->type = token->type;
    init_fd_org(redir, token);
    redir->file = xstrdup(token->next->content);
    redir->hdc_fd = -1;
    redir->is_eof_quoted = is_quoted(token->next->segments);
    return redir;
}

static void redir_add_back(cmd_t* cmd, redir_t* new) {
    redir_t* last;

    if (!cmd->redirs) {
        cmd->redirs = new;
        return;
    }
    last = cmd->redirs;
    while (last->next) {
        last = last->next;
    }
    last->next = new;
}

void add_redir_to_cmd(cmd_t* cmd, token_t** token) {
    redir_t* redir;

    redir = new_redir(*token);
    redir_add_back(cmd, redir);
    *token = (*token)->next->next;
}
