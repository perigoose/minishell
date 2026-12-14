#include <stdlib.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

void free_segments(segment_t* segments) {
    segment_t* tmp;

    while (segments) {
        tmp = segments->next;
        free(segments->str);
        free(segments);
        segments = tmp;
    }
}

static void free_segment_array(segment_t** segment_array) {
    segment_t** tmp;

    if (!segment_array) {
        return;
    }
    tmp = segment_array;
    while (*segment_array) {
        free_segments(*segment_array++);
    }
    free(tmp);
}

static void free_redirs(redir_t* redirs) {
    redir_t* tmp;

    while (redirs) {
        tmp = redirs->next;
        free(redirs->file);
        if (redirs->hdc_fd != -1) {
            close(redirs->hdc_fd);
        }
        free(redirs);
        redirs = tmp;
    }
}

void free_cmd(cmd_t* cmd) {
    ft_arrfree(cmd->argv);
    ft_arrfree(cmd->assigns);
    free_redirs(cmd->redirs);
    free_segment_array(cmd->seg_array);
    free(cmd);
}
