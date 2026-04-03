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
- [ ] https://claude.ai/chat/3ef18fa8-3ca2-43ea-85d9-ec03979e9cb0
- [ ] https://github.com/copilot/c/427ce8bf-5f93-442e-a2d7-79a18bace05f
- [ ] Review with Claude
- [ ] Cleaning and leaks
- [ ] Wildcards
- [ ] Prio
- [ ] Syntax errors
- [ ] Signals
- [ ] Heredocs
- [ ] Auto-tests for heredocs
- [ ] Auto-tests for unexported variables
- [ ] Auto-tests for script mode (mish script.sh)
- [ ] Finish up tester
- [ ] Check comments on the 2 PRs
- [ ] Tests
- [ ] Pbs pablo (fuite de fds, de guillemets, de messages d'erreur et pipes de plus de 1024 bytes)

--------------------------------------------------------------------------------------------------------------------------------------------

# Cleaning and leaks

## To free

- [ ] env (TODO: check logic)
- [ ] prompt (TODO: check logic)
- [ ] lexer tokens
- [ ] ast_root
- [ ] Implement ft_strjoinfree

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
- [ ] There is always an outfile01 that remains after misht...
- [ ] Handle tabulations in lexer ?
- [ ] Un redir sans rien (e.g. `> lucas`)devrait creer le fichier mais mish ne fait rien
- [ ] `a="1 2 3"; printf '<%s>\n' $a` except with `"$a"`, does not work
- [ ] `1>&2` makes our minishell crash
- [ ] Closed fds (the command can fail or have an unexpected behavior)
- [ ] Test assignment & command on a same line (w/ and w/o export)
- [ ] `$>` gives a dirty error in mish
- [ ] Redirections w/o commands (not necessary?)
- [ ] Symbolic links (cf. lstat)
- [ ] `_` shows up when we do `export` but it does not in bash
- [ ] Ameliorer le nom des fonctions (surtout toutes celles qui s'appellent handle)

--------------------------------------------------------------------------------------------------------------------------------------------

# Heredocs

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

```

```bash
# OK!
cat << eof
<c-d>
```

```bash
# TODO: SIGINT (FAILURE (main))
cat << eof
hello
<c-c>
echo $?
```

- [x] Fix line numbers
- [x] Quoted EOF should prevent expansion
- [x] Send warning when heredoc receives a ctrl-D
- [ ] Tests
- [ ] Compliance with global variable guidelines
- [ ] Tester (manual + implement auto ?)
- [ ] Very minor issue: quand je remonte l'historique de mon shell dans le heredoc, j'ai juste la premiere ligne alors que bash donne tout
- [ ] Taille du pipe buffer du pipe
    Le pipe a une taille max (65536 octets = 64 Ko sous linux).
    En collant un heredoc enorme, on remplit le pipe (write(fd[1], line, len)).
    Une fois plein, write() va se bloquer (block) en attendant que l'autre cote soit lu...
    Mais la commande n'etant pas lance, le minishell va freeze (deadlock).
    Parade 1: Tout garder en mémoire (gros char *, liste chaînée) au debut et ne creer et remplir le pipe qu'au moment du fork() juste avant l'exécution
    Parade 2: Faire un fork() pendant la collecte du heredoc : l'enfant lit le prompt et écrit dans le pipe, et le parent attend (pas compris)

--------------------------------------------------------------------------------------------------------------------------------------------

# Wildcards

--------------------------------------------------------------------------------------------------------------------------------------------

# Signals

I am lost.

- [x] Heredoc: Signal should use sigaction
- [ ] SA_RESTART or 0 ?
- [ ] Illegal macros to remove?
- [ ] ^C: line number not updated
- [ ] ^C: exit status only updated after another line
- [ ] ^C on sleep 10 gives a double prompt
        -> not anymore apparently (because of illegal macros?)
        -> fork not closed? (https://42born2code.slack.com/archives/CMX2R5JSW/p1681215508224769)

--------------------------------------------------------------------------------------------------------------------------------------------

# Syntax errors

How should we handle syntax errors ?

- Work in mish, not in bash:
    - Unclosed quotes (not required by subject)
    - Commands starting with `&&`, `||` or `|`
    - Multiple parentheses `(((ls)))`

--------------------------------------------------------------------------------------------------------------------------------------------

# Tests

- [x] `export a====4`
- [x] Heredoc: quoted EOF prevent expansion
- [x] Heredoc: SQ are expanded
- [x] Heredoc: $?
- [x] Heredoc: delimiters `$a` and `'$a'`
- [ ] Heredoc: multiline
- [ ] Redirs & fds (file does not exist, weird ones like 1<, ...)
- [ ] Redirs: multiple redirections (e.g. `echo lucas > 1 > 2`)
- [ ] Redirs: https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16
- [ ] Redirs: Command + redir + end of command (e.g. `echo Hello > file World`)
- [ ] Redirs: >&- closes a file desctiptor
- [ ] Edge cases (link in README)
- [ ] Tester: re-check outfiles
- [ ] Tester: all bonus tests
- [ ] Tester: manual tests
- [ ] Tester: all auto tests that I can
- [ ] Tester: unexported variables (in pipes, child vs. parent, if line displays in non-interactive mode (misht))
- [ ] Tester: cd (all cases)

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
- [ ] Print process group when doing SIGQUIT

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

--------------------------------------------------------------------------------------------------------------------------------------------

# To review

- [ ] Volatile sig_atomic_t
