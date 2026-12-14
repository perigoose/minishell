#include <signal.h>
#include <unistd.h>

#include "minishell.h"

static void sigint_hdc_handler(int signal) {
    g_signal = signal;
    close(STDIN_FILENO);
}

void sig_setup_hdc_signals(void) {
    struct sigaction sa;

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sa.sa_handler = sigint_hdc_handler;
    sigaction(SIGINT, &sa, NULL);
}

void sig_setup_child_signals(void) {
    sig_sigint_default();
    sig_sigquit_default();
}
