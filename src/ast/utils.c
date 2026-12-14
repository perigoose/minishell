#include "libft.h"
#include "minishell.h"

node_t* new_node(node_type_t type) {
    node_t* node;

    node = xcalloc(1, sizeof(node_t));
    node->type = type;
    if (type == NODE_CMD) {
        node->cmd = xcalloc(1, sizeof(cmd_t));
    }
    return node;
}

void flatten_pipeline_to_list(node_t* node, list_t** cmds) {
    if (!node) {
        return;
    }
    if (node->type == NODE_PIPE) {
        flatten_pipeline_to_list(node->left, cmds);
        flatten_pipeline_to_list(node->right, cmds);
    }
    if (node->type == NODE_CMD) {
        ft_lstadd_back(cmds, xlstnew(node->cmd));
    }
}
