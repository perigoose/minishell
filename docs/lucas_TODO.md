# TODO

## General flow

### 1. Lexer

OK

### 2. Parser (AST)

OK

### 3. Expansion (variables + wildcards)

-> SEB

* WORD → expand variables and wildcards
* DOUBLE_QUOTED → expand variables only
* SINGLE_QUOTED → literal, no expansion

### 4. Execution

-> LUCAS

* Execute AST recursively
* Redirections handled in CMD before fork
* Parentheses control priority only, no subshell

```pseudocode
exec(node):
  if CMD: exec_cmd(node)
  if PIPE: exec_pipe(left, right)
  if AND: exec(left) == 0 ? exec(right) : return status
  if OR: exec(left) != 0 ? exec(right) : return status
  if GROUP: exec(child)
```

--------------------------------------------------------------------------------------------------------------------------------------------

## TODO

- [ ] Tests: implement an automated tester (instead of manual checking)
- [ ] Build a strong error handling strategy, especially for failed mallocs (and syntax issues in lexer, parser?) and avoid leaks !
- [ ] Syntax error: ignore or make it fail ?

--------------------------------------------------------------------------------------------------------------------------------------------

## FEATURES TO IMPLEMENT (OR NOT ?)

- Mandatory:
    - [ ] Redirections (and proper behavior if file does not exist)
    - [ ] Redirection from stdin/stdout/stderr (i.e. 1> file). NOTE: will be probably weird with 1<, 2<, 1<<, 2<<... (command failures ?)
    - [ ] Heredocs
    - [ ] unset
        -> should we put the shell variables somewhere in memory ?
        -> or should unset only be used for environment variables ?
    - [ ] `*` (bonus)

- Probably mandatory:
    - [ ] Command + redir + end of command (e.g. `echo Hello > 1 World`)
    - [ ] Multiple redirections (e.g. `echo lucas > 1 > 2`)
    - [ ] $ followed by invalid character (e.g. >) -> syntax error
    - [ ] $ followed by alphanum characters that don't expand to anything -> it's fine
    - [ ] $ followed by nothing -> literal character
    - [ ] Proper behavior when asignment & command on a same line ?
    - [ ] Variable expansions without {} (e.g. $USER)
    - [ ] Commands with line jumps ?
    - [ ] Closed fds ? (the command can fail or have an unexpected behavior)
    - [ ] Quotes inside quotes
    - [ ] `cd ..`


- IDK:
    - [ ] cd -
    - [ ] `-`, `.` (they also seem to work by themselves, when not coming after a command)
    - [ ] 'Normal' bash variables (e.g. a = 2)
    - [ ] Properly open bash, vim, less ?
    - [ ] Redirections WITHOUT commands e.g. `1>&2` (but it is apparently executed in a subshell, so we should probably not do it!). Note: gives exite code 0

- Could be nice:
    - [ ] Positional parameters (incl. $0)
    - [ ] `~` (WARN: it cannot be followed by anything)
    - [ ] noclobber redirections

- Probably not necessary:
    - [ ] Complicated paremeter expansions (e.g. `${parameter-word}`)
    - [ ] Pipefail
    - [ ] Dollar-SQ: $'' (probably not because uses a backlash)
    - [ ] `!`

- Not necessary:
    - [ ] IFS
    - [ ] {1..3}, {1,2,3}
    - [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)
