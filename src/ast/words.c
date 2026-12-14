#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

static int cnt_argv(char** argv) {
    int len;

    len = 0;
    while (argv && argv[len]) {
        len++;
    }
    return len;
}

static segment_t* dup_segments(segment_t* src) {
    segment_t* head;

    head = NULL;
    while (src) {
        add_segment_back(&head, new_segment(src->str, src->quote_type));
        src = src->next;
    }
    return head;
}

static void grow_cmd_argv(cmd_t* cmd, int len, token_t* token) {
    char** new_argv;
    segment_t** new_segs;

    new_argv = xmalloc((len + 2) * sizeof(char*));
    new_segs = xmalloc((len + 2) * sizeof(segment_t*));
    ft_memcpy(new_argv, cmd->argv, len * sizeof(char*));
    ft_memcpy(new_segs, cmd->seg_array, len * sizeof(segment_t*));
    new_argv[len] = xstrdup(token->content);
    new_segs[len] = dup_segments(token->segments);
    new_argv[len + 1] = NULL;
    new_segs[len + 1] = NULL;
    free(cmd->argv);
    free(cmd->seg_array);
    cmd->argv = new_argv;
    cmd->seg_array = new_segs;
}

void add_word_to_cmd(cmd_t* cmd, token_t** token) {
    int len;

    len = cnt_argv(cmd->argv);
    grow_cmd_argv(cmd, len, *token);
    *token = (*token)->next;
}
