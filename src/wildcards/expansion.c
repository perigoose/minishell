#include "libft.h"
#include "minishell.h"

// 1. Collect matches for argv[i], 2. decode stars, 3. append to new_argv
static void expand_one_argv_entry(char* arg, char*** new_argv) {
    char** matches;
    char** old;
    int j;

    matches = get_wildcard_matches(arg);
    j = 0;
    while (matches[j]) {
        decode_stars(matches[j++]);
    }
    old = *new_argv;
    *new_argv = xarrjoin(*new_argv, matches);
    ft_arrfree(old);
    ft_arrfree(matches);
}

// Expand wildcards in cmd->argv, replacing argv with the expanded version
void expand_wildcards_in_cmd(cmd_t* cmd) {
    int i;
    char** new_argv;

    if (!cmd || !cmd->argv) {
        return;
    }
    new_argv = xcalloc(1, sizeof(char*));
    i = 0;
    while (cmd->argv[i]) {
        expand_one_argv_entry(cmd->argv[i++], &new_argv);
    }
    ft_arrfree(cmd->argv);
    cmd->argv = new_argv;
}
