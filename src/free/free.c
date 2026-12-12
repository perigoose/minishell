#include "minishell.h"

void free_env(env_t* env) {
    env_t* tmp;

    while (env) {
        tmp = env->next;
        free(env->key);
        free(env->value);
        free(env);
        env = tmp;
    }
}

void free_tokens(token_t* tokens) {
    token_t* tmp;

    while (tokens) {
        tmp = tokens->next;
        free(tokens->content);
        free_segments(tokens->segments);
        free(tokens);
        tokens = tmp;
    }
}

void free_ast(node_t* node) {
    if (!node) {
        return;
    }
    free_ast(node->left);
    free_ast(node->right);
    if (node->cmd) {
        free_cmd(node->cmd);
    }
    free(node);
}

void free_sh(sh_t* sh) {
    if (!sh) {
        return;
    }
    free_env(sh->env);
    free_ast(sh->ast);
    free(sh->prompt);
}
