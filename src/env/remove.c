#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

void remove_env_var(env_t** env, char* key) {
    env_t* to_free;

    while (*env) {
        if (!ft_strcmp(key, (*env)->key)) {
            to_free = *env;
            *env = (*env)->next;
            free(to_free->key);
            free(to_free->value);
            free(to_free);
            return;
        }
        env = &(*env)->next;
    }
}
