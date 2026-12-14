#include "libft.h"
#include "minishell.h"

int my_env(sh_t* sh) {
    env_t* current;

    current = sh->env;
    while (current) {
        if (current->value && current->is_exported) {
            ft_printf("%s=%s\n", current->key, current->value);
        }
        current = current->next;
    }
    return 0;
}
