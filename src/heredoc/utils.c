#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

static char* build_tempfile_path(void) {
    char* pid_str;
    char* path;

    pid_str = xitoa(getpid());
    path = xstrjoinfree("/tmp/.mish_hdc_", pid_str, S2);
    return path;
}

int create_hdc_tempfile(int* wfd, int* rfd) {
    char* path;

    path = build_tempfile_path();
    *wfd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0600);
    if (*wfd == -1) {
        free(path);
        return 0;
    }
    *rfd = open(path, O_RDONLY);
    unlink(path);
    free(path);
    if (*rfd == -1) {
        close(*wfd);
        return 0;
    }
    return 1;
}

static void write_hdc_line(char* line, redir_t* redir, int fd, sh_t* sh) {
    char* expanded;

    if (redir->is_eof_quoted) {
        ft_putendl_fd(line, fd);
    } else {
        expanded = expander(line, sh);
        ft_putendl_fd(expanded, fd);
        free(expanded);
    }
}

int read_hdc(redir_t* redir, int fd, sh_t* sh, char* (*read_fn)(void)) {
    int start_line_nb;
    char* line;

    start_line_nb = sh->line_nb;
    while (1) {
        line = read_fn();
        if (!line) {
            if (g_signal) {
                return 0;
            }
            return err_heredoc_eof(redir, start_line_nb, sh);
        }
        sh->line_nb++;
        if (!ft_strcmp(line, redir->file)) {
            free(line);
            return 1;
        }
        write_hdc_line(line, redir, fd, sh);
        free(line);
    }
}
