# High-level TODO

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
- [x] Add Tester
- [x] Word Splitting
- [x] Repasser tout le tester sans $TESTER_DIR dans mon environnement
- [x] Pass tester (automatic tests)
- [x] Check that all errors go to stderr
- [ ] Test and fix Heredocs
- [ ] Unexported variables
- [ ] Cleaning and leaks
- [ ] Prio
- [ ] Syntax errors
- [ ] Tests
- [ ] Wildcard (BONUS)

--------------------------------------------------------------------------------------------------------------------------------------------

# Test and fix Heredocs

-> Not working or not tested yet

- [ ] Fix the signal issue
- [ ] In heredocs, Quoted EOF -> no expansion
- [ ] ⚠︎ In heredocs, SQ ARE expanded !
- [ ] Test behavior of heredocs with signals
- [ ] Update signal functions to sigaction
- [ ] Send warning when heredoc receives a ctrl-D instead of an EOF
- [ ] Autres tests: https://claude.ai/chat/b77eb1e8-e311-48c4-9beb-f04284b97d16
- [ ] Tester delimiter = `$VAR`
- [ ] Check that we comply with global variable requirement

## Tout copier DIRECTEMENT Ne marche pas:

```bash
cat << EOF
hello
world
EOF
```

## A essayer avec l'expansion de variables

```bash
NAME="toto"
cat << EOF
Hello $NAME
EOF
```

## PAS d'expansion si le délimiteur est quoté

```bash
cat << 'EOF'
Hello $NAME
$?
EOF
```

## $? dans le heredoc doit être évalué au moment de la lecture

```bash
false
cat << EOF
exit code: $?
EOF
# Attendu: exit code: 1  (bash évalue $? au moment du readline, pas de l'exec)
```

## heredoc + pipe

```bash
cat << eof | tr a-z A-Z
> hello world
> eof
minishell: dup2: Bad file descriptor
```

## Probleme: taille du buffer du pipe

- Le pipe a une taille max (65536 octets = 64 Ko sous linux)

- En collant un heredoc enorme, on remplit le pipe (write(fd[1], line, len))
  Une fois plein, write() va se bloquer (block) en attendant que l'autre cote soit lu...
  Mais la commande n'etant pas lance, le minishell va freeze (deadlock).

- Parade 1: Tout garder en mémoire (gros char *, liste chaînée) au debut et ne creer et remplir le pipe qu'au moment du fork() juste avant l'exécution
- Parade 2: Faire un fork() pendant la collecte du heredoc : l'enfant lit le prompt et écrit dans le pipe, et le parent attend (pas compris)

--------------------------------------------------------------------------------------------------------------------------------------------

# Unexported variables

```bash
VAR="hello world"
# minishell: VAR="hello: command not found

export VAR="hello world"
# minishell: export: 'world"': not a valid identifier
```

--------------------------------------------------------------------------------------------------------------------------------------------

# Cleaning and leaks

## TODO

- [ ] Clean code
- [ ] Clean exit statuses
- [ ] Leaks
- [ ] Nominette

## Ideas

- [ ] Prefer SUCCESS/FAILURE or 1/0 ?
- [ ] `if (function(arg) == FAILURE)` or `if (!function(arg))`

### Refactor arg segments ?

```C
typedef struct s_arg
{
    char            *value;
    t_word_segment  *segments;
}   t_arg;
```

Et cmd->args serait un t_arg ** (tableau NULL-terminated).
Mais — ça casse execve(path, cmd->argv, envp) qui attend un char **.
Tu devrais construire un char ** juste avant execve. C'est un trade-off.
Eviter de toucher: gain minime, gros refactor.

--------------------------------------------------------------------------------------------------------------------------------------------

# Prio

- [ ] Mish `exports` empty variables but bash does not (`export a` should not work, but `export a=` should work!)
- [ ] Variables that are not exported (and being able to expand, unset them) -- They should not show in env...
      But are we actually supposed to make them work ? Because IDK if `a=1`. But yeah we kind of have to, right? To be able to `export a` for example, which doesn't work at the moment
- [ ] unset
    -> should we put the shell variables somewhere in memory ?
    -> or should unset only be used for environment variables ?
- [ ] Mish does not print on several line: `printf '<%s>\n' $A` (except with `"$A"`)
- [ ] Exit prints nothing on ctrl-D
- [ ] `1>&2` makes our minishell crash
- [ ] Closed fds (the command can fail or have an unexpected behavior)
- [ ] Assignment & command on a same line (w/ and w/o export)
- [ ] `$>` gives a dirty error in mish
- [ ] Redirections w/o commands (not necessary?)
- [ ] Symbolic links (cf. lstat)

--------------------------------------------------------------------------------------------------------------------------------------------

# Syntax errors

How should we handle syntax errors ?

- Work in mish, not in bash:
    - Unclosed quotes (not required by subject)
    - Commands starting with `&&`, `||` or `|`
    - Multiple parentheses `(((ls)))`

--------------------------------------------------------------------------------------------------------------------------------------------

# Tests

- [ ] Test redirections & fds (file does not exist, weird ones like 1<, ...)
- [ ] https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16
- [ ] Tester (recheck outfiles)
- [ ] Tester (manual tests)
- [ ] Test edge cases (link in README)
- [ ] Command + redir + end of command (e.g. `echo Hello > file World`)
- [ ] Multiple redirections (e.g. `echo lucas > 1 > 2`)
- [ ] All flavors of cd
- [ ] `export a======4` is allowed
- [ ] `_` shows up when we do `export` but it does not in bash
- [ ] Verifier vieille PR (commentaires + todo)

## To add

- [x] `exit >/dev/null`
- [x] `exit 2>/dev/null`
- [ ] `export`

--------------------------------------------------------------------------------------------------------------------------------------------

# Could do

- [ ] Weird redirections
- [ ] Update $SHLVL
- [ ] Change printf to fprintf
- [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)
- [ ] In env, bash shows `\E` and mish shows `^[` in variables like LESSTERMCAP

--------------------------------------------------------------------------------------------------------------------------------------------

# Won't do

- Commands with line jumps (and some don't work in bash as well)
- Error message for `.`
- `bash -c`
- Positional parameters ($0, $1...)
- $$
- Aliases and .mishrc
- IFS
- Indicate line of errors in non-interactive mode
- Most bash variables (`_`, `!`, `!!`)
- Pipefail
- Noclobber redirections
