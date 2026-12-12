#include "minishell.h"

static node_t* parse_parentheses(token_t** token) {
    node_t* inner;

    if (!*token || (*token)->type != LEFT_PAREN) {
        return parse_cmd(token);
    }
    *token = (*token)->next;
    inner = parser(token);
    *token = (*token)->next;
    return inner;
}

static node_t* attach_pipe(token_t** token, node_t* left) {
    node_t* node;

    node = new_node(NODE_PIPE);
    node->left = left;
    *token = (*token)->next;
    node->right = parse_parentheses(token);
    return node;
}

static node_t* parse_pipeline(token_t** token) {
    node_t* left;

    left = parse_parentheses(token);
    while (*token && (*token)->type == PIPE) {
        left = attach_pipe(token, left);
    }
    return left;
}

static node_t* attach_and_or(token_t** token, node_t* left) {
    node_t* node;

    if ((*token)->type == AND) {
        node = new_node(NODE_AND);
    } else {
        node = new_node(NODE_OR);
    }
    node->left = left;
    *token = (*token)->next;
    node->right = parse_pipeline(token);
    return node;
}

node_t* parser(token_t** token) {
    node_t* left;

    left = parse_pipeline(token);
    while (*token && ((*token)->type == AND || (*token)->type == OR)) {
        left = attach_and_or(token, left);
    }
    return left;
}
