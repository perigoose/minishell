#include <stdio.h>
#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

char* xchrtostr(char c) {
    char* res;

    res = ft_chrtostr(c);
    if (!res) {
        perror("mish: ft_chrtostr");
        exit(1);
    }
    return res;
}

char* xstrdup(const char* s) {
    char* dup;

    dup = ft_strdup(s);
    if (!dup) {
        perror("mish: ft_strdup");
        exit(1);
    }
    return dup;
}

char* xstrjoin(const char* s1, const char* s2) {
    char* res;

    res = ft_strjoin(s1, s2);
    if (!res) {
        perror("mish: ft_strjoin");
        exit(1);
    }
    return res;
}

char* xstrjoinfree(char* s1, char* s2, free_mode_t mode) {
    char* res;

    res = ft_strjoinfree(s1, s2, mode);
    if (!res) {
        perror("mish: ft_strjoinfree");
        exit(1);
    }
    return res;
}

char* xsubstr(const char* s, unsigned int start, size_t len) {
    char* res;

    res = ft_substr(s, start, len);
    if (!res) {
        perror("mish: ft_substr");
        exit(1);
    }
    return res;
}
