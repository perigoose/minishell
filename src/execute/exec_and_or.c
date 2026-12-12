#include "minishell.h"

int exec_and(node_t* node, sh_t* sh) {
    int status;

    status = exec_node(node->left, sh);
    if (!status) {
        status = exec_node(node->right, sh);
    }
    return status;
}

int exec_or(node_t* node, sh_t* sh) {
    int status;

    status = exec_node(node->left, sh);
    if (status) {
        status = exec_node(node->right, sh);
    }
    return status;
}
