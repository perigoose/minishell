#include "minishell.h"

static char* get_display_path(sh_t* sh) {
    char cwd[PATH_MAX];
    char* home;
    size_t home_len;

    if (!getcwd(cwd, sizeof(cwd))) {
        ft_strlcpy(cwd, ".", sizeof(cwd));
    }
    home = get_env_var_value(sh->env, "HOME");
    if (!home) {
        return xstrdup(cwd);
    }
    home_len = ft_strlen(home);
    if (!ft_strncmp(cwd, home, home_len) && (cwd[home_len] == '/' || cwd[home_len] == '\0')) {
        return xstrjoin("~", cwd + home_len);
    }
    return xstrdup(cwd);
}

static char* build_user(sh_t* sh) {
    char* user;
    char* res;

    user = get_env_var_value(sh->env, "USER");
    if (!user) {
        user = "user";
    }
    res = xstrjoin("\001\033[1;30;41m\002", user);
    return xstrjoinfree(res, "@minishell\001\033[22;33;49m\002 ", S1);
}

char* build_prompt(sh_t* sh) {
    char* prompt;
    char* st;

    prompt = build_user(sh);
    prompt = xstrjoinfree(prompt, get_display_path(sh), BOTH);
    if (sh->exit_status) {
        st = xstrjoinfree("\001\033[31m\002 ", xitoa(sh->exit_status), S2);
        prompt = xstrjoinfree(prompt, st, BOTH);
    }
    return xstrjoinfree(prompt, "\001\033[m\002 $ ", S1);
}
