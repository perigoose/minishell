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
- [x] Auto-tests for heredocs
- [x] Auto-tests for unexported variables
- [x] Wildcards
- [ ] Comments (so I can display descriptions in my tester)
- [ ] Cleaning and leaks
- [ ] Variables
- [ ] Redirections
- [ ] Heredocs
- [ ] Signals
- [ ] Syntax
- [ ] Tester
- [ ] Check comments on the 2 PRs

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
- [ ] Improve function names (e.g. `handle...`)
- [ ] Choose SUCCESS/FAILURE or 1/0
- [ ] Choose `if (function(arg) == FAILURE)` or `if (!function(arg))`
- [ ] Clean exit statuses
- [ ] Leaks
- [ ] Nominette

--------------------------------------------------------------------------------------------------------------------------------------------

# Variables

- [ ] a=1 b=2 cmd -> in cmd environment, disappear after, but are not expanded (it's done before)!
- [ ] a=1 b=2 -> In parent environment (but not yet exported)
- [ ] `a="1 2 3"; printf '<%s>\n' $a` except with `"$a"`, does not work
- [ ] Test assignment & command on a same line (w/ and w/o export)
- [ ] `_` shows up when we do `export` but it does not in bash

--------------------------------------------------------------------------------------------------------------------------------------------

# Redirections

- [ ] &>
- [ ] >&
- [ ] `1>&2` makes our minishell crash (this should mean calling dup2)
- [ ] Closed fds (the command can fail or have an unexpected behavior)
- [ ] Fd leaks
- [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)
- [ ] Weird redirections
- [ ] Redirections w/o commands (not necessary?)

--------------------------------------------------------------------------------------------------------------------------------------------

# Heredocs

- [x] Fix line numbers
- [x] Quoted EOF should prevent expansion
- [x] Send warning when heredoc receives a ctrl-D
- [x] Tester
- [ ] Very minor issue: quand je remonte l'historique de mon shell dans le heredoc, j'ai juste la premiere ligne alors que bash donne tout
- [ ] Compliance with global variable guidelines
- [ ] Taille du pipe buffer du pipe
        Le pipe a une taille max (65536 bytes = 64 Ko sous linux).
        Pablo ne pouvait lire que 1024 bytes pour sa premiere eval, donc on est pas mal nous.
        En collant un heredoc enorme, on remplit le pipe (write(fd[1], line, len)).
        Une fois plein, write() va se bloquer (block) en attendant que l'autre cote soit lu...
        Mais la commande n'etant pas lance, le minishell va freeze (deadlock).
        Parade 1: Tout garder en mémoire (gros char *, liste chaînée) au debut et ne creer et remplir le pipe qu'au moment du fork() juste avant l'exécution
        Parade 2: Faire un fork() pendant la collecte du heredoc : l'enfant lit le prompt et écrit dans le pipe, et le parent attend (pas compris)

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
- [x] ^D after signal
- [ ] Could do: print process group when doing SIGQUIT

--------------------------------------------------------------------------------------------------------------------------------------------

# Syntax

- [ ] `$>` gives a dirty error in mish
- [ ] Pass tester
- [ ] Work in mish, not in bash:
    - Unclosed quotes (not required by subject)
    - Commands starting with `&&`, `||` or `|`
    - Multiple parentheses `(((ls)))`
- [ ] Error message for `.`
- [ ] Error message for `;`

--------------------------------------------------------------------------------------------------------------------------------------------

# Tester

- [x] `export a====4`
- [x] Heredoc: quoted EOF prevent expansion
- [x] Heredoc: SQ are expanded
- [x] Heredoc: $?
- [x] Heredoc: delimiters `$a` and `'$a'`
- [x] Heredoc: multiline
- [x] Redirs: `> a` without nothing creates the file a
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
- [ ] Tester: remove duplicates
- [ ] Tester: manual tests (and automate what I can)
- [ ] Tester: review everything

--------------------------------------------------------------------------------------------------------------------------------------------

# To review

- [ ] Volatile sig_atomic_t
- [ ] Comprendre pourquoi on utilise readline (et pas GNL?)

--------------------------------------------------------------------------------------------------------------------------------------------

# Could do

- [ ] Symbolic links (cf. lstat)
- [ ] Script mode
- [ ] Handle tabs in lexer
- [ ] Update $SHLVL
- [ ] In env, bash shows `\E` and mish shows `^[` in variables like LESSTERMCAP

--------------------------------------------------------------------------------------------------------------------------------------------

# Won't do

- `bash -c`
- Positional parameters ($0, $1...)
- Process ID of the current shell ($$)
- Aliases and .mishrc
- IFS
- Pipefail
- Noclobber redirections
