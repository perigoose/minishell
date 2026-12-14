#include <stdlib.h>

#include "libft.h"
#include "minishell.h"

// Split pattern at last '/' into dir + base (dir "" -> cwd)
static void split_pattern(char* pattern, char** dir, char** base) {
    char* last_slash;

    last_slash = ft_strrchr(pattern, '/');
    if (!last_slash) {
        *dir = xstrdup("");
        *base = xstrdup(pattern);
    } else {
        *dir = xsubstr(pattern, 0, last_slash - pattern + 1);
        *base = xstrdup(last_slash + 1);
    }
}

// Literal fallback: return ['pattern', NULL] when no match found
static char** make_literal_matches(char* pattern) {
    char** matches;

    matches = xcalloc(2, sizeof(char*));
    matches[0] = xstrdup(pattern);
    return matches;
}

// Allocate, fill, and sort the matches array
// Falls back to literal on opendir race (rare but possible)
static char** collect_matches(char* dir, char* base, char* pattern, int cnt) {
    char** matches;
    int filled;

    matches = xcalloc(cnt + 1, sizeof(char*));
    filled = fill_matches(dir, base, matches, cnt);
    if (filled <= 0) {
        ft_arrfree(matches);
        return make_literal_matches(pattern);
    }
    sort_matches(matches, filled);
    return matches;
}

// Public entry: returns sorted matches for pattern (or 'pattern' if no match)
char** get_wildcard_matches(char* pattern) {
    char* dir;
    char* base;
    char** matches;
    int cnt;

    split_pattern(pattern, &dir, &base);
    cnt = cnt_matches(dir, base);
    if (cnt == 0) {
        matches = make_literal_matches(pattern);
    } else {
        matches = collect_matches(dir, base, pattern, cnt);
    }
    free(dir);
    free(base);
    return matches;
}
