# TODO

## High-level TODO

- [x] Input loop
- [x] Lexer
- [x] Parser / AST
- [x] Pipes
- [x] Executor
- [x] Redirections
- [x] Signals
- [x] Environment variables
- [x] Builtins
- [x] Heredocs
- [x] Variable expansion
- [x] Display path
- [x] Non-interactive mode
- [x] Tester
- [x] Word Splitting
- [x] Repasser tout le tester sans $TESTER_DIR dans mon environnement
- [x] Pass tester (automatic tests)
- [x] Check that all errors go to stderr
- [ ] Handle unexported variables
- [ ] Verifier cas avec les outfiles
- [ ] Pass tester (manual tests)
- [ ] Test edge cases (link in README)
- [ ] Solve all issues in this document
- [ ] Error handling / Prevent leaks / Valgrind
- [ ] Clean the code (including exit statuses) / Norminette
- [ ] Wildcard (BONUS)
- [ ] Verifier commentaires PR + ma TODO sur la PR

--------------------------------------------------------------------------------------------------------------------------------------------

## My tests

- [x] `exit >/dev/null`
- [x] `exit 2>/dev/null`

--------------------------------------------------------------------------------------------------------------------------------------------

## Probleme Lexer

2. Unexported variables
```bash
VAR="hello world"
minishell: VAR="hello: command not found
```

```bash
export VAR="hello world"
minishell: export: 'world"': not a valid identifier
```

`printf '<%s>\n' $VAR` devrait imprimer sur plusieurs lignes si VAR="hello world" alors que moi ca n'imprime que sur une ligne

--------------------------------------------------------------------------------------------------------------------------------------------

## Builtins

- [ ] Export: it seems we export empty variables but bash does not (`export a` should not work, but `export a=` should work!)
- [ ] Variables that are not exported (and being able to expand, unset them) -- They should not show in env...
      But are we actually supposed to make them work ? Because IDK if `a=1`. But yeah we kind of have to, right? To be able to `export a` for example, which doesn't work at the moment
- [ ] unset
    -> should we put the shell variables somewhere in memory ?
    -> or should unset only be used for environment variables ?

--------------------------------------------------------------------------------------------------------------------------------------------

## Error Handling

Build a strong error handling strategy (malloc, libft, leaks...)

- [ ] ./<dir> gives an execve error, but bash displays a "is a directory" error
- [ ] ./euh gives a "minishell: ./euh: command not found", but bash gives a "no such file or directory error"

--------------------------------------------------------------------------------------------------------------------------------------------

## Syntax errors

How should we handle syntax errors (lexer & parser): ignore ? make it fail ?

- [ ] Unclosed / orphan parentheses
- [ ] Double parentheses
- [ ] Quotes inside quotes

--------------------------------------------------------------------------------------------------------------------------------------------

## Testing

- [ ] Test redirections & fds (when file does not exist, weird ones 1<, 2<, ...)
- [ ] https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16
- [ ] Symbolic links (cf. lstat)

--------------------------------------------------------------------------------------------------------------------------------------------

## Test Variable expansion

- [x] WORD and DQ -> expansion
- [ ] ⚠︎ WORD and DQ -> bash splits words (!= zsh), `"$VAR"` to prevent it !
- [ ] SQ → no expansion
- [ ] In heredocs, Quoted EOF -> no expansion
- [ ] ⚠︎ In heredocs, SQ ARE expanded !
- [ ] Wildcard expansion
- [ ] CHECK: Quote Removal -> execve should not receive them
- [ ] Test expansion of `$CMD`

## Refactor arg segments ?

typedef struct s_arg
{
    char            *value;
    t_word_segment  *segments;
}   t_arg;

Et cmd->args serait un t_arg ** (tableau NULL-terminated).

Mais — ça casse execve(path, cmd->argv, envp) qui attend un char **.
Tu devrais construire un char ** juste avant execve. C'est un trade-off.

Vu que t'es en minishell et que ça marche déjà, je toucherais pas à cette archi. Le vrai gain serait minime pour le refactor que ça implique.
--------------------------------------------------------------------------------------------------------------------------------------------

## Heredocs (not working or not tested yet)

- [ ] Test behavior of heredocs with signals
- [ ] Update signal functions to sigaction
- [ ] Send warning when heredoc receives a ctrl-D instead of an EOF
- [ ] Autres tests: https://claude.ai/chat/b77eb1e8-e311-48c4-9beb-f04284b97d16
- [ ] Tester delimiter = `$VAR`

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

- [ ] `| ls` does not give a syntax error (but it should)
- [ ] Prevent ctrl-r (back-i-search) from glitching
- [ ] Nettoyer toute la logique (i.e exit statuses)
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
    - [ ] Redirections WITHOUT commands e.g. `1>&2` (but it is apparently executed in a subshell, so we should probably not do it!). Note: gives exite code 0
    - [ ] `export _` is not supposed to do anything?
    - [ ] Bash goes to symlinks (`/etc`, using `$PWD` ?) but minishell goes to the symlinked directory (`/private/env`, using `getcwd()`)

- Could be nice:
    - [ ] $$
    - [ ] Weird redirect shell
    - [ ] cd -
    - [ ] Interactive mode with `-c` (apparently, it is not expected)
    - [ ] Positional parameters (incl. $0)
    - [ ] `~` (WARN: it cannot be followed by anything)
    - [ ] noclobber redirections
    - [ ] Handle a .minishellrc that we could source from the root
    - [ ] Display current location
    - [ ] Update $SHLVL
    - [ ] Handle aliases
    - [ ] Change printf to fprintf

- Probably not necessary:
    - [ ] Some errors give line indicators in non-interactive mode (export, cd)
    - [ ] Pipefail
    - [ ] Dollar-SQ: $'' (probably not because uses a backlash)
    - [ ] `!`
    - [ ] Update `_` env variable with the last executed command
    - [ ] In env, bash shows `\E` and mish shows `^[` in variables like LESSTERMCAP

- Not necessary:
    - [ ] IFS
    - [ ] Complicated paremeter expansions (e.g. `${parameter-word}`)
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
