#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

static void sigint_handler(int signal) {
    g_signal = signal;
    write(1, "\n", 1);
    close(STDIN_FILENO);
}

static void sig_sigint_shell(void) {
    struct sigaction sa;

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sa.sa_handler = sigint_handler;
    sigaction(SIGINT, &sa, NULL);
}

void sig_setup_parent_signals(void) {
    sig_sigint_shell();
    sig_sigquit_ignore();
}

int handle_child_status(int status) {
    if (WIFSIGNALED(status)) {
        if (WTERMSIG(status) == SIGINT) {
            ft_putstr_fd("\n", 2);
        } else if (WTERMSIG(status) == SIGQUIT) {
            ft_putstr_fd("Quit: 3\n", 2);
        }
        return 128 + WTERMSIG(status);
    }
    return WEXITSTATUS(status);
}
