#include "minishell.h"

int my_unset(char** argv, sh_t* sh) {
    argv++;
    while (*argv) {
        remove_env_var(&sh->env, *argv++);
    }
    return 0;
}
