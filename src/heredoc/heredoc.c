#include "minishell.h"

static int prepare_hdc(redir_t* redir, sh_t* sh) {
    if (sh->is_interactive) {
        return prepare_hdc_interactive(redir, sh);
    }
    return prepare_hdc_non_interactive(redir, sh);
}

int collect_hdc(node_t* node, sh_t* sh) {
    redir_t* redir;

    if (!node) {
        return 1;
    }
    if (node->type == NODE_CMD) {
        redir = node->cmd->redirs;
        while (redir) {
            if (redir->type == HEREDOC && !prepare_hdc(redir, sh)) {
                return 0;
            }
            redir = redir->next;
        }
        return 1;
    }
    if (!collect_hdc(node->left, sh)) {
        return 0;
    }
    return collect_hdc(node->right, sh);
}
