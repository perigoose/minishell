#include <limits.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

// Not defined on macOS: fall back to the POSIX minimum
#ifndef HOST_NAME_MAX
#define HOST_NAME_MAX _POSIX_HOST_NAME_MAX
#endif

// Like \h in bash (hostname up to the 1st '.')
static char* get_short_hostname(void) {
    char host[HOST_NAME_MAX + 1];
    char* dot;

    if (gethostname(host, sizeof(host)) == -1) {
        return xstrdup("host");
    }
    dot = ft_strchr(host, '.');
    if (dot) {
        *dot = '\0';
    }
    return xstrdup(host);
}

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

static char* build_user_host(sh_t* sh) {
    char* user;
    char* res;

    user = get_env_var_value(sh->env, "USER");
    if (!user) {
        user = "user";
    }
    res = xstrjoin("\001\033[1;31m\002", user);
    res = xstrjoinfree(res, "@", S1);
    res = xstrjoinfree(res, get_short_hostname(), BOTH);
    return xstrjoinfree(res, "\001\033[22;33m\002 ", S1);
}

char* build_prompt(sh_t* sh) {
    char* prompt;
    char* status;

    prompt = build_user_host(sh);
    prompt = xstrjoinfree(prompt, get_display_path(sh), BOTH);
    prompt = xstrjoinfree(prompt, "\001\033[m\002\n", S1);
    if (sh->exit_status) {
        status = xstrjoinfree("\001\033[31m\002", xitoa(sh->exit_status), S2);
        status = xstrjoinfree(status, "\001\033[m\002 ", S1);
        prompt = xstrjoinfree(prompt, status, BOTH);
    }
    return xstrjoinfree(prompt, "$ ", S1);
}
