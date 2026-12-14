#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

// This function duplicates `key` and `value` (deep copy)
static env_t* new_env_var(char* key, char* value, int is_exported) {
    env_t* node;

    node = xcalloc(1, sizeof(env_t));
    node->key = xstrdup(key);
    if (value) {
        node->value = xstrdup(value);
    }
    node->is_exported = is_exported;
    return node;
}

static void add_env_var_back(env_t** env, env_t* new) {
    env_t* last;

    if (!*env) {
        *env = new;
        return;
    }
    last = *env;
    while (last->next) {
        last = last->next;
    }
    last->next = new;
}

// Sets an env variable from its `key` and `value`
void set_env_var(env_t** env, char* key, char* value, int is_exported) {
    env_t* var;

    var = get_env_var(*env, key);
    if (!var) {
        add_env_var_back(env, new_env_var(key, value, is_exported));
    } else {
        if (value) {
            free(var->value);
            var->value = xstrdup(value);
        }
        var->is_exported |= is_exported;
    }
}

// Sets an env variable from the "key=value" string (`=` must be present)
void parse_and_set_env_var(env_t** env, char* var, int is_exported) {
    char* equal;
    char* key;

    equal = ft_strchr(var, '=');
    if (!equal) {
        set_env_var(env, var, NULL, is_exported);
    } else {
        key = xsubstr(var, 0, equal - var);
        set_env_var(env, key, equal + 1, is_exported);
        free(key);
    }
}

env_t* init_env(char** envp) {
    env_t* env;

    env = NULL;
    while (*envp) {
        parse_and_set_env_var(&env, *envp++, 1);
    }
    return env;
}
