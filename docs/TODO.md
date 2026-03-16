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
- [ ] Etre sur qu'on utilise bien ft_strchr(=)
- [ ] Unexported variables
- [ ] Test and fix Heredocs
- [ ] Prio
- [ ] Syntax errors
- [ ] Cleaning and leaks (with comments Seb on the 2 PRs)
- [ ] Tests
- [ ] Wildcard (BONUS)

--------------------------------------------------------------------------------------------------------------------------------------------

# Unexported variables

- `https://github.com/copilot/c/9455a23b-3384-4689-98d1-1c5837174f59`

- a=1 b=2 cmd -> IN cmd environment, disappear after, but are not expanded (it's done before)!
- a=1 b=2 -> In parent environment (but not yet exported)

-> Les tests passaient bien jusqu'au probleme de ma variable qui est dans l'env de l'enfant alors que je ne l'ai pas exporteee...

```bash
# Minishell — Tests Variables Non Exportées

# Test 1 — Variable simple
# Description: Vérifie qu'une variable définie localement est accessible dans le shell courant
var=hello
echo $var
# Attendu: hello

# Test 2 — Variable non exportée invisible pour env
# Description: Une variable non exportée ne doit pas apparaître dans env
var=hello
env | grep var
# Attendu: (rien)

# Test 3 — Export après création
# Description: Vérifie qu'une variable devient visible dans env après export
var=hello
export var
env | grep var
# Attendu: var=hello

# Test 4 — Export direct
# Description: Création et export en même temps
export test=42
echo $test
# Attendu: 42

# Test 5 — Variable non exportée dans un enfant
# Description: Une variable non exportée n’est pas visible dans un processus enfant
var=hello
bash -c 'echo $var'
# Attendu: (vide)

# Test 6 — Variable exportée dans un enfant
# Description: Une variable exportée doit être accessible dans un processus enfant
export var=hello
bash -c 'echo $var'
# Attendu: hello

# Test 7 — Remplacement de variable
# Description: Vérifie que la valeur d'une variable peut être modifiée
var=hello
var=bye
echo $var
# Attendu: bye

# Test 8 — Modification après export
# Description: Modification d’une variable déjà exportée doit se propager
var=hello
export var
var=bye
bash -c 'echo $var'
# Attendu: bye

# Test 9 — Variable vide
# Description: Une variable vide doit renvoyer une ligne vide
var=
echo $var
# Attendu: (vide)

# Test 10 — Variable inexistante
# Description: Echo d’une variable non définie renvoie vide
echo $notexist
# Attendu: (vide)

# Test 11 — Export sans valeur
# Description: Export d’une variable sans valeur crée var=
export test
env | grep test
# Attendu: test=

# Test 12 — Affichage de export
# Description: Export affiche toutes les variables exportées
export
# Attendu: liste des variables exportées (PATH, HOME...)

# Test 13 — Env ignore les variables non exportées
# Description: Seules les variables exportées apparaissent dans env
var=hello
export test=42
env
# Attendu: test=42, pas var

# Test 14 — Unset sur variable exportée
# Description: unset doit supprimer la variable exportée
var=hello
export var
unset var
env | grep var
# Attendu: (vide)

# Test 15 — Export d'une variable vide
# Description: Une variable vide exportée apparaît avec var=
export empty=
env | grep empty
# Attendu: empty=

# Test 16 — Variable locale modifiée après export
# Description: Modification d’une variable exportée doit se refléter dans env
var=hello
export var
var=bye
env | grep var
# Attendu: var=bye

# Test 17 — Export multiple
# Description: Plusieurs variables peuvent être exportées en une seule commande
export a=1 b=2 c=3
env | grep a
env | grep b
env | grep c
# Attendu: a=1, b=2, c=3

# Test 18 — Export d'une variable déjà exportée
# Description: Exporter une variable déjà exportée ne change rien
export var=hello
export var
env | grep var
# Attendu: var=hello
```

--------------------------------------------------------------------------------------------------------------------------------------------

# Test and fix Heredocs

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
- [ ] Mish `exports` empty variables but bash does not (`export a` should not work, but `export a=` should work!)
- [ ] Variables that are not exported (and being able to expand, unset them) -- They should not show in env...
      But are we actually supposed to make them work ? Because IDK if `a=1`. But yeah we kind of have to, right? To be able to `export a` for example, which doesn't work at the moment
- [ ] unset
    -> should we put the shell variables somewhere in memory ?
    -> or should unset only be used for environment variables ?
- [ ] Mish does not print on several line: `printf '<%s>\n' $A` (except with `"$A"`)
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

- [ ] Change printf to fprintf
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
