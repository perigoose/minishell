# TODO

## Variable expansion

- [ ] WORD → expand variable
- [ ] DOUBLE_QUOTED → expand variable
- [ ] SINGLE_QUOTED → literal, no expansion (e.g. touch `$file`)
- [ ] /!\ Bash fait du word splitting (!= zsh) pour les WORD et les DOUBLE_QUOTED

- Expansion des variables ($)
- Word Splitting : espaces + pas de guillemets doubles => elle doit être séparée en plusieurs arguments
- Expansion des wildcards (*) : On cherche les fichiers correspondants.
- Quote Removal : On enlève les ' et " qui ont servi à protéger les chaînes, car execve ne doit pas les recevoir.

--------------------------------------------------------------------------------------------------------------------------------------------

## High-level TODO

- [x] Input loop
- [x] Lexer
- [x] Parser / AST (bonus)
- [x] Pipes
- [x] Executor
- [x] Redirections
- [x] Signals
- [x] Environment variables
- [x] Builtins
- [x] Heredocs
- [ ] Variable expansion
- [ ] Wildcard (bonus)
- [ ] Error handling

--------------------------------------------------------------------------------------------------------------------------------------------

## General TODO

- [ ] Expansion should work within the heredoc (SAUF SI EOF EST DOUBLE OU SINGLE QUOTED)
- [ ] Si delimiter = `$VAR`, meme comportement qu'au dessus et `$VAR` doit fonctionner comme eof
- [ ] Test expansion ($CMD)
- [ ] Test behavior of heredoc with signals
- [ ] Test that the builtins are used and not system commands (e.g. `env`)
- [ ] Fix exit builtin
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

### Probleme: taille du buffer du pipe

- Le pipe a une taille max (65536 octets = 64 Ko sous linux)

- En collant un heredoc enorme, on remplit le pipe (write(fd[1], line, len))
  Une fois plein, write() va se bloquer (block) en attendant que l'autre cote soit lu...
  Mais la commande n'etant pas lance, le minishell va freeze (deadlock).

- Parade 1: Tout garder en mémoire (gros char *, liste chaînée) au debut et ne creer et remplir le pipe qu'au moment du fork() juste avant l'exécution
- Parade 2: Faire un fork() pendant la collecte du heredoc : l'enfant lit le prompt et écrit dans le pipe, et le parent attend (pas compris)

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
    - [ ] Update $SHLVL
    - [ ] Prevent ctrl-r (back-i-search) from glitching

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

--------------------------------------------------------------------------------------------------------------------------------------------

## Subject

- [x] Display a prompt when waiting for a new command.

- [x] Have a working history.

- [x] Search and launch the right executable (based on the PATH variable or using a relative or an absolute path).

- [ ] Use at most one global variable to indicate a received signal.
      Consider the implications: this approach ensures that your signal handler will not access your main data structures.
      Be careful, this global variable must only store the signal number and must not provide any additional information or access to data.
      Therefore, using "norm" type structures in the global scope is forbidden.

- [ ] Not interpret unclosed quotes or special characters which are not required by the subject such as \ (backslash) or ; (semicolon).

- [ ] Handle ’ (single quote) which should prevent the shell from interpreting the meta-characters in the quoted sequence.

- [ ] Handle " (double quote) which should prevent the shell from interpreting the meta-characters in the quoted sequence except for $ (dollar sign).

- [x] Implement the following redirections:
    - [x] < should redirect input.
    - [x] > should redirect output.
    - [x] << should be given a delimiter, then read the input until a line containing the delimiter is seen. However, it doesn’t have to update the history!
    - [x] >> should redirect output in append mode.

- [x] Implement pipes (| character). The output of each command in the pipeline is connected to the input of the next command via a pipe.

- [ ] Handle environment variables ($ followed by a sequence of characters) which should expand to their values.

- [ ] Handle $? which should expand to the exit status of the most recently executed foreground pipeline.

- [ ] Handle ctrl-C, ctrl-D and ctrl-\ which should behave like in bash.

- [ ] In interactive mode:
    - [ ] ctrl-C displays a new prompt on a new line.
    - [ ] ctrl-D exits the shell.
    - [ ] ctrl-\ does nothing.

- [ ] Your shell must implement the following built-in commands:
    - [ ] echo with option -n
    - [ ] cd with only a relative or absolute path
    - [ ] pwd with no options
    - [ ] export with no options
    - [ ] unset with no options
    - [ ] env with no options or arguments
    - [ ] exit with no options
