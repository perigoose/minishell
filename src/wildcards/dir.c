#include <dirent.h>

#include "libft.h"
#include "minishell.h"

static DIR* open_pattern_dir(char* dir) {
    if (!*dir) {
        return opendir(".");
    }
    return opendir(dir);
}

// Respects hidden-file rule
static int is_match(char* base, char* name) {
    if (!ft_strcmp(name, ".") || !ft_strcmp(name, "..")) {
        return 0;
    }
    if (name[0] == '.' && base[0] != '.') {
        return 0;
    }
    return match_pattern(base, name);
}

// Concat dir + name (or strdup name, if dir "")
static char* build_match(char* dir, char* name) {
    if (!*dir) {
        return xstrdup(name);
    }
    return xstrjoin(dir, name);
}

// 1st pass: count entries matching base in dir
int cnt_matches(char* dir, char* base) {
    DIR* d;
    struct dirent* entry;
    int cnt;

    d = open_pattern_dir(dir);
    if (!d) {
        return 0;
    }
    cnt = 0;
    entry = readdir(d);
    while (entry) {
        if (is_match(base, entry->d_name)) {
            cnt++;
        }
        entry = readdir(d);
    }
    closedir(d);
    return cnt;
}

// 2nd pass: fill pre-allocated array with matched names
// Return the number of entries filled, -1 if opendir fails
int fill_matches(char* dir, char* base, char** matches, int cnt) {
    DIR* d;
    struct dirent* entry;
    int i;

    d = open_pattern_dir(dir);
    if (!d) {
        return -1;
    }
    i = 0;
    entry = readdir(d);
    while (entry && i < cnt) {
        if (is_match(base, entry->d_name)) {
            matches[i++] = build_match(dir, entry->d_name);
        }
        entry = readdir(d);
    }
    closedir(d);
    return i;
}
