#include <stdio.h>
#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

void* xmalloc(size_t size) {
    void* p;

    p = malloc(size);
    if (!p) {
        perror("mish: malloc");
        exit(1);
    }
    return p;
}

void* xcalloc(size_t nmemb, size_t size) {
    void* p;

    p = ft_calloc(nmemb, size);
    if (!p) {
        perror("mish: ft_calloc");
        exit(1);
    }
    return p;
}
