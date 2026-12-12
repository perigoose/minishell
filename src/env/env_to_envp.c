#include "minishell.h"

static void build_envp_entry(char** envp, int i, env_t* env) {
    char* joined;

    joined = xstrjoin(env->key, "=");
    envp[i] = xstrjoinfree(joined, env->value, S1);
}

// Only exported variables with non-null values
char** env_list_to_array(env_t* env) {
    char** envp;
    int i;

    envp = xcalloc(cnt_exported_env_var(env, 0) + 1, sizeof(char*));
    i = 0;
    while (env) {
        if (env->value && env->is_exported) {
            build_envp_entry(envp, i++, env);
        }
        env = env->next;
    }
    envp[i] = NULL;
    return envp;
}
