#include <unistd.h>

#include "minishell.h"

// No fork: SIGINT terminates the script, line_nb advances live.
int prepare_hdc_non_interactive(redir_t* redir, sh_t* sh) {
    int wfd;
    int rfd;
    int status;

    if (!create_hdc_tempfile(&wfd, &rfd)) {
        err_perror("heredoc", sh);
        return 0;
    }
    status = read_hdc(redir, wfd, sh, read_line_non_interactive);
    close(wfd);
    if (!status) {
        close(rfd);
        return 0;
    }
    redir->hdc_fd = rfd;
    return 1;
}
