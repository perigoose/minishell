#ifndef MINISHELL_H
#define MINISHELL_H

/*****************/
/*   LIBRARIES   */
/*****************/

#include <dirent.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

// readline.h uses FILE without including <stdio.h>
#include <readline/history.h>
#include <readline/readline.h>

#include "libft.h"

/**************/
/*   MACROS   */
/**************/

#define LLONG_MAX 9223372036854775807LL
#define BUF_SIZE 4096
#define WILDCARD_CASE_SENSITIVE 0
#ifdef __APPLE__
#define PATH_MAX 1024
#elif __linux__
#define PATH_MAX 4096
#else
#error "Unsupported OS"
#endif

/* *************** */
/*     SIGNALS     */
/* *************** */

extern volatile sig_atomic_t g_signal;

/* ************************** */
/*     STRUCTURES (LEXER)     */
/* ************************** */

typedef enum token_type {
    WORD,
    PIPE,
    AND,
    OR,
    LEFT_PAREN,
    RIGHT_PAREN,
    REDIR_IN,
    REDIR_OUT,
    HEREDOC,
    APPEND,
    INVALID,
} token_type_t;

typedef enum quote_type {
    UNQUOTED,
    SINGLE_QUOTED,
    DOUBLE_QUOTED,
} quote_type_t;

// A segment is a part of a word (e.g. 'hello'1"world"2)
typedef struct segment {
    char* str;
    quote_type_t quote_type;
    struct segment* next;

} segment_t;

typedef struct token {
    token_type_t type;
    int fd;
    char* content;
    segment_t* segments;
    struct token* next;
} token_t;

/* ************************ */
/*     STRUCTURES (AST)     */
/* ************************ */

typedef enum node_type {
    NODE_CMD,
    NODE_PIPE,
    NODE_AND,
    NODE_OR,
} node_type_t;

typedef struct redir {
    token_type_t type;
    int fd_org;
    char* file;
    int hdc_fd;
    int is_eof_quoted;
    struct redir* next;
} redir_t;

typedef struct cmd {
    char** argv;
    char** assigns;
    redir_t* redirs;
    segment_t** seg_array;
} cmd_t;

// Nodes are one of:
// 	- operators -> branches (&&, ||, |)
// 	- commands -> leaves
typedef struct node {
    node_type_t type;
    struct node* left;
    struct node* right;
    cmd_t* cmd;
} node_t;

/* ************************* */
/*     STRUCTURES (PIPE)     */
/* ************************* */

typedef struct pipe_ctx {
    list_t* head;
    list_t* cmd;
    int prev_read;
    int fd[2];
} pipe_ctx_t;

/* **************************** */
/*     STRUCTURES (HEREDOC)     */
/* **************************** */

typedef struct hdc_ctx {
    redir_t* redir;
    int wfd;
    int rfd;
    int cnt_fd[2];
} hdc_ctx_t;

/* ************************** */
/*     STRUCTURES (SHELL)     */
/* ************************** */

typedef struct env {
    char* key;
    char* value;
    int is_exported;
    struct env* next;
} env_t;

typedef struct sh {
    env_t* env;
    char* prompt;
    node_t* ast;
    int is_running;
    int exit_status;
    int line_nb;
    int cmd_line_nb;
    int is_interactive;
    int saved_stdin;
} sh_t;

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

/* *********** */
/*     AST     */
/* *********** */

// branches.c
node_t* parser(token_t** token);

// leaves.c
node_t* parse_cmd(token_t** token);

// redirs.c
void add_redir_to_cmd(cmd_t* cmd, token_t** token);

// utils.c
node_t* new_node(node_type_t type);
void flatten_pipeline_to_list(node_t* node, list_t** cmds);

// words.c
void add_word_to_cmd(cmd_t* cmd, token_t** token);

/* **************** */
/*     Builtins     */
/* **************** */

// cd.c
int my_cd(cmd_t* cmd, sh_t* sh);

// echo.c
int my_echo(char** argv);

// env.c
int my_env(sh_t* sh);

// exit.c
int my_exit(char** argv, sh_t* sh);

// export.c
int is_valid_identifier(char* str);
int my_export(char** argv, sh_t* sh);

// export_print.c
void print_export(sh_t* sh);

// pwd.c
int my_pwd(sh_t* sh);

// unset.c
int my_unset(char** argv, sh_t* sh);

/* *********** */
/*     Env     */
/* *********** */

// env_to_envp.c
char** env_list_to_array(env_t* env);

// read.c
env_t* get_env_var(env_t* env, char* key);
char* get_env_var_value(env_t* env, char* key);
int cnt_exported_env_var(env_t* env, int include_null_values);

// remove.c
void remove_env_var(env_t** env, char* key);

// init.c
void set_env_var(env_t** env, char* key, char* value, int exported);
void parse_and_set_env_var(env_t** env, char* var, int is_exported);
env_t* init_env(char** envp);

/* ************** */
/*     Errors     */
/* ************** */

// cd.c
int err_cd_chdir(char** argv, sh_t* sh);
int err_cd_home_not_set(sh_t* sh);
void err_cd_null_directory(sh_t* sh);
int err_cd_oldpwd_not_set(sh_t* sh);
int err_cd_too_many_arguments(sh_t* sh);

// cmd.c
int err_cmd_is_dir(char* cmd_name, sh_t* sh);
int err_cmd_no_permission(char* cmd_name, sh_t* sh);
int err_cmd_no_such_file(char* cmd_name, sh_t* sh);
int err_cmd_not_found(char* cmd_name, sh_t* sh);

// errors.c
void print_mish_error_prefix(sh_t* sh);
int err_perror(char* s, sh_t* sh);

// exit.c
int err_exit_numeric_argument(char* arg, sh_t* sh);
int err_exit_too_many_arguments(sh_t* sh);

// export.c
void err_export_invalid_identifier(char* arg, sh_t* sh);

// heredoc.c
int err_heredoc_eof(redir_t* redir, int start_line_nb, sh_t* sh);

// redirs.c
void err_redir_ambiguous(redir_t* redir, sh_t* sh);
void err_redir_dup2(sh_t* sh);
void err_redir_perror(redir_t* redir, sh_t* sh);

// syntax.c
int err_syntax(token_t* token, char* line, sh_t* sh);
int err_syntax_invalid_token(token_t* token, sh_t* sh);
int err_syntax_missing_quote(char quote, sh_t* sh);
int err_syntax_paren_usage(sh_t* sh);
int err_syntax_unsupported_fd(token_t* token, sh_t* sh);

/* *************** */
/*     Execute     */
/* *************** */

// assigns.c
void split_assigns(cmd_t* cmd);
void apply_assigns_to_env(env_t** env, char** assigns, int exported);
void exec_pure_assign(cmd_t* cmd, sh_t* sh);

// exec_and_or.c
int exec_and(node_t* node, sh_t* sh);
int exec_or(node_t* node, sh_t* sh);

// exec_builtins.c
int is_builtin(char* cmd_name);
int exec_builtin_parent(cmd_t* cmd, sh_t* sh);

// exec_cmd.c
int exec_cmd(cmd_t* cmd, sh_t* sh);

// exec_node.c
int exec_node(node_t* node, sh_t* sh);

// exec_pipe_child.c
void exec_pipe_child(pipe_ctx_t* ctx, sh_t* sh);

// exec_pipeline.c
int exec_pipeline(node_t* node, sh_t* sh);

// executor_child.c
void child_exit(char* path, char** envp, sh_t* sh, int status);
void executor_child(cmd_t* cmd, sh_t* sh);
void close_inherited_fds(sh_t* sh);

// path_resolve.c
char* resolve_path(char* cmd, env_t* env);
int check_exec_access(char* path, char* cmd, sh_t* sh);

// redirs.c
int handle_redirections(redir_t* redirs, sh_t* sh);

/* ***************** */
/*     Expansion     */
/* ***************** */

// argv.c
void expand_argv(cmd_t* cmd, sh_t* sh);

// expander.c
char* expander(char* str, sh_t* sh);

// redirs.c
int expand_redir_file(redir_t* redir, sh_t* sh);

/* ************ */
/*     Free     */
/* ************ */

// free.c
void free_env(env_t* env);
void free_tokens(token_t* tokens);
void free_ast(node_t* node);
void free_sh(sh_t* sh);

// free_cmd.c
void free_segments(segment_t* segments);
void free_cmd(cmd_t* cmd);

/* *************** */
/*     Heredoc     */
/* *************** */

// heredoc.c
int collect_hdc(node_t* node, sh_t* sh);

// interactive.c
int prepare_hdc_interactive(redir_t* redir, sh_t* sh);

// non_interactive.c
int prepare_hdc_non_interactive(redir_t* redir, sh_t* sh);

// utils.c
int create_hdc_tempfile(int* wfd, int* rfd);
int read_hdc(redir_t* redir, int fd, sh_t* sh, char* (*read_fn)(void));

/* ************* */
/*     Lexer     */
/* ************* */

// control_operators.c
int try_pipe(char** line, token_t* token);
int try_or(char** line, token_t* token);
int try_and(char** line, token_t* token);
int try_paren(char** line, token_t* token);

// lexer.c
void lexer(char* line, token_t** tokens);

// redirs.c
int try_unsupported_fd(char** line, token_t* token);
int try_redir_in(char** line, token_t* token);
int try_heredoc(char** line, token_t* token);
int try_redir_out(char** line, token_t* token);
int try_append(char** line, token_t* token);

// segments.c
segment_t* new_segment(char* str, quote_type_t quote_type);
void add_segment_back(segment_t** segments, segment_t* new);
char* join_segments(segment_t* segments);

// segments_quotes.c
int is_quoted(segment_t* segments);
int was_quoted(cmd_t* cmd, int i);

// token_utils.c
int is_ctrl_op(int type);
int is_ctrl_op_or_rparen(int type);
int is_redir(int type);

// words.c
void lex_word(char** line, token_t* token);

/* ************ */
/*     REPL     */
/* ************ */

// process_line.c
int process_command_line(char* line, sh_t* sh);

// prompt.c
char* build_prompt(sh_t* sh);

// read_line.c
char* read_line_interactive(sh_t* sh);
char* read_line_non_interactive(void);

// repl.c
void shell_repl(sh_t* sh);

// shell_init.c
int init_shell(sh_t* sh, char** envp);

/* *************** */
/*     Signals     */
/* *************** */

// actions.c
void sig_sigint_ignore(void);
void sig_sigquit_ignore(void);
void sig_sigpipe_ignore(void);
void sig_sigint_default(void);
void sig_sigquit_default(void);

// child.c
void sig_setup_hdc_signals(void);
void sig_setup_child_signals(void);

// parent.c
void sig_setup_parent_signals(void);
int handle_child_status(int status);

/* ************** */
/*     Syntax     */
/* ************** */

// syntax.c
int syntax_check(token_t* tokens, char* line, sh_t* sh);

/* ***************** */
/*     Wildcards     */
/* ***************** */

// collect.c
char** get_wildcard_matches(char* pattern);

// dir.c
int cnt_matches(char* dir, char* base);
int fill_matches(char* dir, char* base, char** matches, int cnt);

// expansion.c
void expand_wildcards_in_cmd(cmd_t* cmd);

// match.c
void sort_matches(char** matches, int cnt);
int match_pattern(char* pattern, char* str);

// quotes.c
void encode_quoted_stars(segment_t* segment);
void decode_stars(char* str);

/* *************** */
/*     Xallocs     */
/* *************** */

// xallocs_1.c
void* xmalloc(size_t size);
void* xcalloc(size_t nmemb, size_t size);

// xallocs_2.c
char* xchrtostr(char c);
char* xstrdup(const char* s);
char* xstrjoin(const char* s1, const char* s2);
char* xstrjoinfree(char* s1, char* s2, free_mode_t mode);
char* xsubstr(const char* s, unsigned int start, size_t len);

// xallocs_3.c
char* xitoa(int n);
char** xarrjoin(char** arr1, char** arr2);
char** xsplit(const char* s, char c);
list_t* xlstnew(void* content);

#endif
