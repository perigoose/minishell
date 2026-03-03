# TODO

## General flow

1. Lexer
2. Parser (AST)

### 3. Expansion (SEB)

- [ ] WORD → expand variables
- [ ] DOUBLE_QUOTED → expand variables only
- [ ] SINGLE_QUOTED → literal, no expansion

### 4. Execution (LUCAS)

- [x] Execute AST recursively
- [x] Parentheses control priority only, no subshell
- [x] Fix pipes
- [x] Redirections handled in CMD before fork

--------------------------------------------------------------------------------------------------------------------------------------------

## TODO

- [ ] Fix segfault on ctrl-D
- [ ] Non-interactive mode
- [ ] IMPORTANT: Build a strong error handling strategy, especially for failed mallocs (and syntax issues in lexer, parser?) and avoid leaks !
- [ ] TESTS: implement an automated tester (instead of manual checking)
- [ ] Syntax error: ignore or make it fail ?
- [ ] Failure if unclosed parentheses -> handle properly ?
- [ ] ./<directory> gives an execve error, but bash displays a "is a directory" error
- [ ] ./euh gives a "minishell: ./euh: command not found", but bash gives a "no such file or directory error"
- [ ] Test redirections (when file does not exist, weird redirections e.g. 2<, etc.)
- [ ] (BONUS) `*` (TODO with the variables expansion)
- [ ] unset
    -> should we put the shell variables somewhere in memory ?
    -> or should unset only be used for environment variables ?
- [ ] Experiment with file descriptors, especially the weird ones 1< (https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16)
- [ ] Variables that are not exported (and being able to expand, unset them) -- They should not show in env...
      But are we actually supposed to make them work ? Because IDK if `a=1`. But yeah we kind of have to, right? To be able to `export a` for example, which doesn't work at the moment

--------------------------------------------------------------------------------------------------------------------------------------------

## Builtins

### Fix `cd -`

```bash
$ cd -
/Users/evaristegalois/code/minishell
cd: No such file or directory

```

--------------------------------------------------------------------------------------------------------------------------------------------

## Heredocs (not working or not tested yet)

- Autres tests: https://claude.ai/chat/b77eb1e8-e311-48c4-9beb-f04284b97d16

### Tout copier DIRECTEMENT Ne marche pas:

```bash
cat << EOF
hello
world
EOF
```

### A essayer avec l'expansion de variables

```bash
NAME="toto"
cat << EOF
Hello $NAME
EOF
```

### PAS d'expansion si le délimiteur est quoté

```bash
cat << 'EOF'
Hello $NAME
$?
EOF
```

### $? dans le heredoc doit être évalué au moment de la lecture

```bash
false
cat << EOF
exit code: $?
EOF
# Attendu: exit code: 1  (bash évalue $? au moment du readline, pas de l'exec)
```

### heredoc + pipe

```bash
cat << eof | tr a-z A-Z
> hello world
> eof
minishell: dup2: Bad file descriptor
```

--------------------------------------------------------------------------------------------------------------------------------------------

## Style

- [ ] Prefer SUCCESS/FAILURE or 1/0 ?
- [ ] `if (function(arg) == FAILURE)` or `if (!function(arg))`

--------------------------------------------------------------------------------------------------------------------------------------------

## TESTS

- [ ] Command + redir + end of command (e.g. `echo Hello > file World`)
- [ ] Multiple redirections (e.g. `echo lucas > 1 > 2`)
- [ ] All flavors of cd
- [ ] `export a======4` is allowed
- [ ] `_` shows up when we do `export` but it does not in bash

--------------------------------------------------------------------------------------------------------------------------------------------

## FEATURES TO IMPLEMENT (OR NOT ?)

- Probably mandatory:
    - [ ] $ followed by invalid character (e.g. `$>`) -> syntax error
    - [ ] $ followed by alphanum characters that don't expand to anything -> it's fine
    - [ ] $ followed by nothing -> literal character
    - [ ] Proper behavior when asignment & command on a same line ?
    - [ ] Variable expansions without {} (e.g. $USER)
    - [ ] Commands with line jumps ?
    - [ ] Closed fds ? (the command can fail or have an unexpected behavior)
    - [ ] Quotes inside quotes

- IDK:
    - [ ] `-`, `.` (they also seem to work by themselves, when not coming after a command)
    - [ ] 'Normal' bash variables (e.g. a = 2)
    - [ ] Properly open bash, vim, less ?
    - [ ] Redirections WITHOUT commands e.g. `1>&2` (but it is apparently executed in a subshell, so we should probably not do it!). Note: gives exite code 0
    - [ ] `export _` is not supposed to do anything?

- Could be nice:
    - [ ] cd -
    - [ ] Positional parameters (incl. $0)
    - [ ] `~` (WARN: it cannot be followed by anything)
    - [ ] noclobber redirections
    - [ ] Handle a .minishellrc that we could source from the root
    - [ ] Display current location

- Probably not necessary:
    - [ ] Complicated paremeter expansions (e.g. `${parameter-word}`)
    - [ ] Pipefail
    - [ ] Dollar-SQ: $'' (probably not because uses a backlash)
    - [ ] `!`
    - [ ] Update `_` env variable with the last executed command
    - [ ] In env, bash shows `\E` and msh shows `^[` in variables like LESSTERMCAP

- Not necessary:
    - [ ] IFS
    - [ ] {1..3}, {1,2,3}
    - [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)
