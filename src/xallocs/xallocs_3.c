#include <stdio.h>
#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

char* xitoa(int n) {
    char* res;

    res = ft_itoa(n);
    if (!res) {
        perror("mish: ft_itoa");
        exit(1);
    }
    return res;
}

char** xarrjoin(char** arr1, char** arr2) {
    char** new;

    new = ft_arrjoin(arr1, arr2);
    if (!new) {
        perror("mish: ft_arrjoin");
        exit(1);
    }
    return new;
}

char** xsplit(const char* s, char c) {
    char** res;

    res = ft_split(s, c);
    if (!res) {
        perror("mish: ft_split");
        exit(1);
    }
    return res;
}

list_t* xlstnew(void* content) {
    list_t* new;

    new = ft_lstnew(content);
    if (!new) {
        perror("mish: ft_lstnew");
        exit(1);
    }
    return new;
}
