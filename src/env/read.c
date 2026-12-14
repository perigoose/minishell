#include "libft.h"
#include "minishell.h"

env_t* get_env_var(env_t* env, char* key) {
    while (env) {
        if (!ft_strcmp(key, env->key)) {
            return env;
        }
        env = env->next;
    }
    return NULL;
}

char* get_env_var_value(env_t* env, char* key) {
    env_t* var;

    var = get_env_var(env, key);
    if (!var) {
        return NULL;
    }
    return var->value;
}

int cnt_exported_env_var(env_t* env, int include_null_values) {
    int cnt;

    cnt = 0;
    while (env) {
        if (env->is_exported && (env->value || include_null_values)) {
            cnt++;
        }
        env = env->next;
    }
    return cnt;
}
