#include "minishell.h"

int is_quoted(segment_t* segments) {
    while (segments) {
        if (segments->quote_type != UNQUOTED) {
            return 1;
        }
        segments = segments->next;
    }
    return 0;
}

int was_quoted(cmd_t* cmd, int i) {
    if (!cmd->seg_array || !cmd->seg_array[i]) {
        return 0;
    }
    return is_quoted(cmd->seg_array[i]);
}
