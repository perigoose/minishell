#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

// Extract var_name starting at *str, advance str
static char* parse_var_name(char** str) {
    char* start;

    start = *str;
    while (**str && (ft_isalnum(**str) || **str == '_')) {
        (*str)++;
    }
    return xsubstr(start, 0, *str - start);
}

// Obtain var value as a fresh malloc'd string ("" if undefined)
static char* get_expanded_value(char* key, sh_t* sh) {
    char* value;

    value = get_env_var_value(sh->env, key);
    if (!value) {
        return xstrdup("");
    }
    return xstrdup(value);
}

// Process $VAR, $? or litteral $
static char* expand_dollar(char** str, sh_t* sh) {
    char* key;
    char* value;

    (*str)++;
    if (**str == '?') {
        (*str)++;
        return xitoa(sh->exit_status);
    }
    if (!ft_isalnum(**str) && **str != '_') {
        return xstrdup("$");
    }
    key = parse_var_name(str);
    value = get_expanded_value(key, sh);
    free(key);
    return value;
}

// Append next character or expanded variable to result; advance str
static char* expand_and_step(char* res, char** str, sh_t* sh) {
    char* chunk;

    if (**str == '$') {
        chunk = expand_dollar(str, sh);
    } else {
        chunk = xchrtostr(*(*str)++);
    }
    return xstrjoinfree(res, chunk, BOTH);
}

char* expander(char* str, sh_t* sh) {
    char* res;

    res = xstrdup("");
    while (*str) {
        res = expand_and_step(res, &str, sh);
    }
    return res;
}
