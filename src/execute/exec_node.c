#include "minishell.h"

int exec_node(node_t* node, sh_t* sh) {
    int status;

    if (!node) {
        return 1;
    }
    if (node->type == NODE_AND) {
        status = exec_and(node, sh);
    } else if (node->type == NODE_OR) {
        status = exec_or(node, sh);
    } else if (node->type == NODE_PIPE) {
        status = exec_pipeline(node, sh);
    } else {
        status = exec_cmd(node->cmd, sh);
    }
    sh->exit_status = status;
    return status;
}
