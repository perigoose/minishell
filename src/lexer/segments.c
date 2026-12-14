#include "libft.h"
#include "minishell.h"

segment_t* new_segment(char* str, quote_type_t quote_type) {
    segment_t* segment;

    segment = xcalloc(1, sizeof(segment_t));
    segment->str = xstrdup(str);
    segment->quote_type = quote_type;
    return segment;
}

void add_segment_back(segment_t** segments, segment_t* new) {
    segment_t* last;

    if (!*segments) {
        *segments = new;
        return;
    }
    last = *segments;
    while (last->next) {
        last = last->next;
    }
    last->next = new;
}

char* join_segments(segment_t* segments) {
    char* res;

    if (!segments) {
        return xstrdup("");
    }
    res = xstrdup(segments->str);
    segments = segments->next;
    while (segments) {
        res = xstrjoinfree(res, segments->str, S1);
        segments = segments->next;
    }
    return res;
}
