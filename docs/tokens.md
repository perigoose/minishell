# Symbols
double_quote "
single_quote '
left_paren (
right_paren (
dollar $
left_brace {
right_brace }
pipe |
left_angle_bracket <
righ_angle_bracket >
left_double_angle_bracket <<
righ_double_angle_bracket >>
exit_status $?
star *
double_ampersand &&
double_pipe ||

# Words
cmd cat
argument abc_123.pdf, /, /Applications/AeroSpace.app/Contents
identifier abc_123

---

EXAMPLE TOKENS: WORD, PIPE, REDIR

NOTES:
- Throw error if there is a backslash \ or a semicolon ;
- Handle empty lines
- Not handle flags, to be done locally in echo builtin

---

Les tokens peuvent etre ranges dans une linked list ? (mais il y a l'AST aussi)

typedef struct s_token
{
    char    *type; // double_quote, cmd, id, ..., EOF
    char    *content; // what is in the token
} t_token
