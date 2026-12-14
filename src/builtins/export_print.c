#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

// Creates array from t_env to sort keys more easily (including NULL values)
static env_t** build_array(env_t* env, int cnt) {
    env_t** array;
    int i;

    array = xmalloc(sizeof(env_t*) * cnt);
    i = 0;
    while (env) {
        if (env->is_exported) {
            array[i++] = env;
        }
        env = env->next;
    }
    return array;
}

static void sort_array(env_t** arr, int cnt) {
    int i;
    int j;
    env_t* tmp;

    i = 0;
    while (i <= cnt - 2) {
        j = i + 1;
        while (j <= cnt - 1) {
            if (ft_strcmp(arr[i]->key, arr[j]->key) > 0) {
                tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
            j++;
        }
        i++;
    }
}

static void print_var(env_t* var) {
    if (var->value) {
        ft_printf("declare -x %s=\"%s\"\n", var->key, var->value);
    } else {
        ft_printf("declare -x %s\n", var->key);
    }
}

void print_export(sh_t* sh) {
    env_t** arr;
    int cnt;
    int i;

    cnt = cnt_exported_env_var(sh->env, 1);
    arr = build_array(sh->env, cnt);
    sort_array(arr, cnt);
    i = -1;
    while (++i < cnt) {
        print_var(arr[i]);
    }
    free(arr);
}
