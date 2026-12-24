#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include <readline/readline.h>

#include "minishell.h"

static char* read_hdc_line_interactive(void) { return readline("> "); }

static void hdc_child(hdc_ctx_t* ctx, sh_t* sh) {
    int start_line;
    int cnt_lines;
    int status;

    close(ctx->rfd);
    close(ctx->cnt_fd[0]);
    close_inherited_fds(sh);
    start_line = sh->line_nb;
    status = read_hdc(ctx->redir, ctx->wfd, sh, read_hdc_line_interactive);
    cnt_lines = sh->line_nb - start_line;
    write(ctx->cnt_fd[1], &cnt_lines, sizeof(int));
    close(ctx->cnt_fd[1]);
    close(ctx->wfd);
    if (!status) {
        child_exit(NULL, NULL, sh, 130);
    }
    child_exit(NULL, NULL, sh, 0);
}

// SIG_IGN before fork to avoid ^C race window with sigint_shell handler
static pid_t fork_hdc(hdc_ctx_t* ctx, sh_t* sh) {
    pid_t pid;

    sig_sigint_ignore();
    pid = fork();
    if (pid == -1) {
        sig_setup_parent_signals();
        err_perror("fork", sh);
        return -1;
    }
    if (pid == 0) {
        sig_setup_hdc_signals();
        hdc_child(ctx, sh);
    }
    return pid;
}

static int wait_hdc(pid_t pid) {
    int status;

    waitpid(pid, &status, 0);
    sig_setup_parent_signals();
    if (WIFSIGNALED(status)) {
        g_signal = WTERMSIG(status);
        return 0;
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) == 130) {
        g_signal = SIGINT;
        return 0;
    }
    return WEXITSTATUS(status) == 0;
}

int prepare_hdc_interactive(redir_t* redir, sh_t* sh) {
    hdc_ctx_t ctx;
    pid_t pid;
    int cnt_lines_read;

    ctx.redir = redir;
    if (!create_hdc_tempfile(&ctx.wfd, &ctx.rfd)) {
        err_perror("heredoc", sh);
        return 0;
    }
    if (pipe(ctx.cnt_fd) == -1) {
        close(ctx.wfd);
        close(ctx.rfd);
        err_perror("pipe", sh);
        return 0;
    }
    pid = fork_hdc(&ctx, sh);
    close(ctx.wfd);
    close(ctx.cnt_fd[1]);
    if (pid == -1) {
        close(ctx.rfd);
        close(ctx.cnt_fd[0]);
        return 0;
    }
    if (!wait_hdc(pid)) {
        close(ctx.rfd);
        close(ctx.cnt_fd[0]);
        return 0;
    }
    if (read(ctx.cnt_fd[0], &cnt_lines_read, sizeof(int)) > 0) {
        sh->line_nb += cnt_lines_read;
    }
    close(ctx.cnt_fd[0]);
    redir->hdc_fd = ctx.rfd;
    return 1;
}
