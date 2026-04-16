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
- [x] Comments
- [x] Handle tabs in lexer
- [x] Update $SHLVL
- [ ] Syntax (WIP: en train de changer les token->content en token->fd pour les heredocs et les redirs)
- [ ] Fix gros probleme
- [ ] Various fixes (see below)
- [ ] Cleaning and leaks
- [ ] Mettre les fonctions utiles pour le futur dans ma libft
- [ ] Re-clean Claude: naming conventions (fonctions harmonisees, pluriel/singulier, ordre des arguments dans les fonctions)
- [ ] Re-clean Claude: error handling (mostly malloc, ft_strjoins, itoa non proteges)
- [ ] Tester
- [ ] Check comments on the 2 PRs
- [ ] Review README

--------------------------------------------------------------------------------------------------------------------------------------------

# Syntax

- [ ] Probablement: changer token->content en token->fd ou token->file pour les heredocs / redir
- [ ] `$>` gives a dirty error in mish
- [ ] Work in mish, not in bash:
    - Unclosed quotes (not required by subject)
    - Commands starting with `&&`, `||` or `|`
    - Multiple parentheses `(((ls)))`
- [ ] Quotes: else a la fin dans read_quoted_segment (tester en I, NI, heredoc)
- [ ] Tester
- [ ] Cleanup
- [ ] Syntax error for unclosed token

--------------------------------------------------------------------------------------------------------------------------------------------

# Gros probleme

```c
char	*p = "test";

free(p);
tester avec `echo ls | mish 2>&1` et `2>file
```
--------------------------------------------------------------------------------------------------------------------------------------------

# Wildcards

- Fix ls dir/*

--------------------------------------------------------------------------------------------------------------------------------------------

# Unexported variables

- [ ] Test (in pipes, child vs. parent, if line displays in non-interactive mode (misht))

--------------------------------------------------------------------------------------------------------------------------------------------

# Variables

- [ ] Commandes et variable sur la meme ligne?
- [ ] a=1 b=2 cmd -> in cmd environment, disappear after, but are not expanded (it's done before)!
- [ ] a=1 b=2 -> In parent environment (but not yet exported)
- [ ] `a="1 2 3"; printf '<%s>\n' $a` except with `"$a"`, does not work
- [ ] Test assignment & command on a same line (w/ and w/o export)
- [ ] `_` shows up when we do `export` but it does not in bash

--------------------------------------------------------------------------------------------------------------------------------------------

# Redirections
- [ ] &>
- [ ] >&
- [ ] 1>&2 makes our minishell crash (this should mean calling dup2)
- [ ] >&- closes a file desctiptor
- [ ] Weird redirections (1<, for heredocs as well 2<<...)
- [ ] Closed fds (the command can fail or have an unexpected behavior)
- [ ] Fd leaks
- [ ] Add more tests for redirections w/o commands
- [ ] TESTS: https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16
- [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)

--------------------------------------------------------------------------------------------------------------------------------------------

# Heredocs

- [ ] Add manual tests for line numbers (ctrl-D, etc.)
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


# Other

- [ ] Minor issue: quand je remonte l'historique de mon shell, j'ai juste la premiere ligne alors que bash donne tout

--------------------------------------------------------------------------------------------------------------------------------------------

# Cleaning and leaks

- [ ] Clean code
- [ ] Improve function names (e.g. `handle...`)
- [ ] Choose `if (function(arg) == FAILURE)` or `if (!function(arg))`
- [ ] Choose SUCCESS/FAILURE or 1/0
- [ ] Protect all mallocs
- [ ] Clean exit statuses
- [ ] Leaks
- [ ] Nominette

--------------------------------------------------------------------------------------------------------------------------------------------

# Tester

- [ ] Add tests with literal character '\n'
- [ ] Edge cases (Link in README)
- [ ] cd (all cases)
- [ ] Remove duplicates
- [ ] Tests for line numbers (and maybe add a LINENO variable to test things)
- [ ] Manual tests
- [ ] Final review

--------------------------------------------------------------------------------------------------------------------------------------------

# To review

- [ ] Volatile sig_atomic_t
- [ ] Comprendre pourquoi on utilise readline (et pas GNL?)
- [ ] A-t-on vraiment besoin de content ET segments?

--------------------------------------------------------------------------------------------------------------------------------------------

# Could do

- [ ] Symbolic links (cf. lstat)
- [ ] Script mode
- [ ] In env, bash shows `\E` and mish shows `^[` in variables like LESSTERMCAP
- [ ] cat <<-EOF

--------------------------------------------------------------------------------------------------------------------------------------------

# Won't do

- `bash -c`
- Positional parameters ($1...)
- Process ID of the current shell ($$)
- Aliases and .mishrc
- IFS
- Pipefail
- Noclobber redirections
- SHLVL becomes negative if it is INT_MAX in the parent shell
