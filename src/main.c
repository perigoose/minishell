#include "minishell.h"

volatile sig_atomic_t g_signal = 0;

int main(int argc, char** argv, char** envp) {
    sh_t sh;

    (void)argc;
    if (!init_shell(&sh, argv[0], envp)) {
        ft_putendl_fd("fatal: initialization failed", 2);
        return 1;
    }
    if (sh.is_interactive) {
        sig_setup_parent_signals();
    }
    shell_repl(&sh);
    get_next_line(-1);
    if (sh.is_interactive) {
        rl_clear_history();
    }
    free_env(sh.env);
    return sh.exit_status;
}
