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
- [x] Multiline commands (enabled by deactivating bracketed paste)
- [x] Unexported variables
- [ ] Integrate wildcards
- [ ] Test and fix Heredocs
- [ ] Test signals
- [ ] Auto-tests for heredocs
- [ ] Auto-tests for unexported variables
- [ ] Finish up tester
- [ ] Prio
- [ ] Syntax errors
- [ ] Cleaning and leaks (with comments Seb on the 2 PRs)
- [ ] Tests

--------------------------------------------------------------------------------------------------------------------------------------------

# Test and fix Heredocs

```bash
cat << eof
hello
world
eof
# OK!

a="world"
cat << eof
hello $a
eof
# OK!

a="world"
cat << 'eof'
hello $a
$?
eof
# OK!

a="world"
cat << "eof"
hello $a
$?
eof
# OK!

cat << eof
not eof
 eof
eof
# OK!

cat << eof

eof
# OK!

false
cat << eof
$?
eof
# OK!

# TODO: redirection
cat << eof > /tmp/out.txt
saved
eof
cat /tmp/out.txt
rm /tmp/out.txt

# TODO: pipe
cat << eof | tr a-z A-Z
hello world
eof


# TODO: signals
ctrl-C + heredoc:
- shows a newline
- goes back to prompt
- $? -> 1 (`130` of the child process if we fork)

# TODO: SIGINT (FAILURE (main))
```
cat << eof
hello
<c-c>

# Attendu (comportement bash):
# - Le heredoc est annulé
# - Nouveau prompt s'affiche
# - Aucune commande n'est exécutée
# - $? vaut 1 après

echo $?
# Attendu: 1
```

### Test que le shell lui-même ne quitte pas
```
# Le CTRL+C pendant heredoc NE doit PAS quitter le shell
cat << EOF
<CTRL+C>
# Shell toujours vivant ? Prompt réaffiché ?
echo "still alive"
# Attendu: still alive
```

### Test CTRL+D (EOF)
```
# CTRL+D pendant heredoc = bash affiche un warning et annule
cat << EOF
ligne1
<CTRL+D>

# Attendu (bash): warning "heredoc: delimited by end-of-file (wanted `EOF')"
# La commande cat s'exécute avec ce qui a été tapé jusqu'ici
# Votre minishell n'est pas forcément tenu de reproduire le warning,
# mais NE doit pas crasher ni quitter
```

### Test SIGINT n'affecte pas le shell parent
```
# Ce test vérifie que votre fork est bien géré
cat << EOF
<CTRL+C>
echo $?
# $? doit être 1, et le shell doit être intact

```
- [x] Fix line numbers
- [x] Quoted EOF should prevent expansion
- [x] Send warning when heredoc receives a ctrl-D
- [ ] Tests: https://claude.ai/chat/b77eb1e8-e311-48c4-9beb-f04284b97d16 (1. Finish bracketed space, 2. do the rest)
- [ ] Test other signals (there are issues, signal should use sigaction, check that we comply with global var requirement)
- [ ] Tester (manual + implement auto ?)
- [ ] Heredoc + pipe
    ```bash
    cat << eof | tr a-z A-Z
    > hello world
    > eof
    minishell: dup2: Bad file descriptor
    ```
- [ ] Taille du pipe buffer du pipe
    Le pipe a une taille max (65536 octets = 64 Ko sous linux).
    En collant un heredoc enorme, on remplit le pipe (write(fd[1], line, len)).
    Une fois plein, write() va se bloquer (block) en attendant que l'autre cote soit lu...
    Mais la commande n'etant pas lance, le minishell va freeze (deadlock).
    Parade 1: Tout garder en mémoire (gros char *, liste chaînée) au debut et ne creer et remplir le pipe qu'au moment du fork() juste avant l'exécution
    Parade 2: Faire un fork() pendant la collecte du heredoc : l'enfant lit le prompt et écrit dans le pipe, et le parent attend (pas compris)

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

--------------------------------------------------------------------------------------------------------------------------------------------

# Prio

- [x] Add line numbers to errors (passing for the ones in tester)
- [ ] Handle tabulations in lexer ?
- [ ] `a="1 2 3"; printf '<%s>\n' $a` except with `"$a"`, does not work
- [ ] `1>&2` makes our minishell crash
- [ ] Closed fds (the command can fail or have an unexpected behavior)
- [ ] Test assignment & command on a same line (w/ and w/o export)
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
- [ ] Thoroughly test multiline heredocs because I had a segfault at some point
- [ ] Tester (recheck outfiles)
- [ ] Tester (all bonus tests)
- [ ] Tester (manual tests)
- [ ] Test edge cases (link in README)
- [ ] Test unexported variables (in pipes, child vs. parent, if line displays in non-interactive mode (misht))
- [ ] Command + redir + end of command (e.g. `echo Hello > file World`)
- [ ] Multiple redirections (e.g. `echo lucas > 1 > 2`)
- [ ] All flavors of cd
- [ ] `export a======4` is allowed
- [ ] `_` shows up when we do `export` but it does not in bash
- [ ] Verifier vieille PR (commentaires + todo)
- [x] Heredoc: quoted EOF prevent expansion
- [x] Heredocs: SQ are expanded
- [x] Heredoc: $?
- [ ] Herodocs: delimiters `$a` and `'$a'`
- [ ] Add autotests that check `exit` exit statuses ?

## To add

- [x] `exit >/dev/null`
- [x] `exit 2>/dev/null`
- [ ] `export`

--------------------------------------------------------------------------------------------------------------------------------------------

# Could do

- [ ] Weird redirections
- [ ] Update $SHLVL
- [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)
- [ ] In env, bash shows `\E` and mish shows `^[` in variables like LESSTERMCAP
- [ ] Other execution modes (`bash -c`, `bash script`)
- [ ] Comments (#)
- [ ] Error message for `.`
- [ ] Error message for `;`


--------------------------------------------------------------------------------------------------------------------------------------------

# Won't do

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
