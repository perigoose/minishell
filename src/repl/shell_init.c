#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <readline/readline.h>

#include "libft.h"
#include "minishell.h"

static void set_shlvl(sh_t* sh) {
    char* str;
    int lvl;

    str = get_env_var_value(sh->env, "SHLVL");
    if (!str) {
        lvl = 1;
    } else {
        lvl = ft_atoi(str) + 1;
    }
    str = xitoa(lvl);
    set_env_var(&sh->env, "SHLVL", str, 1);
    free(str);
}

void init_shell(sh_t* sh, char* argv_0, char** envp) {
    ft_bzero(sh, sizeof(sh_t));
    // Sort wildcard matches with the user's locale
    setlocale(LC_COLLATE, "");
    sh->env = init_env(envp);
    set_shlvl(sh);
    set_env_var(&sh->env, "0", argv_0, 0);
    sh->is_running = 1;
    sh->is_interactive = isatty(STDIN_FILENO);
    sh->saved_stdin = -1;
    // With bracketed paste, readline returns a multi-line paste as one line with embedded '\n'
    // Mish splits commands per readline call, not on '\n', so we disable it
    // Each pasted line then runs as its own command
    if (sh->is_interactive) {
        rl_variable_bind("enable-bracketed-paste", "off");
    }
}
