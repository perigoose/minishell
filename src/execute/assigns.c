#include "libft.h"
#include "minishell.h"

static int cnt_assign_prefix(char** argv) {
    int n;

    n = 0;
    while (ft_isinset('=', argv[n]) && is_valid_identifier(argv[n])) {
        n++;
    }
    return n;
}

// argv: [a=1, b=2, echo, hi] -> assigns: [a=1, b=2], argv: [echo, hi]
void split_assigns(cmd_t* cmd) {
    int n;
    int i;

    n = cnt_assign_prefix(cmd->argv);
    if (n == 0) {
        return;
    }
    cmd->assigns = xmalloc((n + 1) * sizeof(char*));
    i = 0;
    while (i < n) {
        cmd->assigns[i] = cmd->argv[i];
        i++;
    }
    cmd->assigns[n] = NULL;
    i = 0;
    while (cmd->argv[n + i]) {
        cmd->argv[i] = cmd->argv[n + i];
        i++;
    }
    cmd->argv[i] = NULL;
}

// Assign before command? -> exported to child process (except for builtins)
void apply_assigns_to_env(env_t** env, char** assigns, int exported) {
    int i;

    i = 0;
    while (assigns && assigns[i]) {
        parse_and_set_env_var(env, assigns[i++], exported);
    }
}

void exec_pure_assign(cmd_t* cmd, sh_t* sh) {
    int i;

    i = 0;
    while (cmd->assigns[i]) {
        parse_and_set_env_var(&sh->env, cmd->assigns[i++], 0);
    }
}
