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
- [x] Syntax
- [ ] Finish cleaning code (protect mallocs, no leaks, no fd leaks, correctly propagate errors, no redundancy, professional code, ...)
        - [ ] Heredoc
        - [ ] Wildcards
        - [ ] Builtins
        - [ ] Signals (in the end, I want to see if they work when everything is done)
        - [ ] Valgrind
- [ ] Expander.c est le top en matiere de blindage erreur et d'atomicite des fonctions: make sure everything is of the same standard
- [ ] Last quote detection in read_quoted_segment?
- [ ] There are many if checks for !var, !*var... Some are probably redundant and to remove
- [ ] Add utils functions to libft
- [ ] Harmonize error messages and make sure they're propagated properly (some are not very descriptive)
- [ ] Check all redirections/fd edge cases
- [ ] From Okraus: Support 2> because useful, but not 3> or higher (syntax error)
- [ ] Tester dup/pipe/open/fork en mettant ulimit -n 20 par exemple
- [ ] Tester avec un malloc qui randomly fail (ou allocateur hook LD_PRELOAD ou en allouant des TB)
- [ ] Harmonize exit codes in error functions (0, exit code...)
- [ ] Pass tester (including mish_only and readme edge cases)
- [ ] Harmonize all names: functions, types, files, tok, seg, singular/plural, order of args in funcs... and make sure function declarations are identical to definitions
- [ ] Check comments on the 2 PRs
- [ ] Review README

--------------------------------------------------------------------------------------------------------------------------------------------

# Wildcards

- Fix ls dir/*
- expand_wildcards_in_cmd (wildcards_dir.c) : les wildcards avec chemin
  absolu/relatif ne marchent pas (ex: `ls /path/to/*`). count_matches et
  fill_matches utilisent toujours opendir(".") au lieu d'extraire le
  dirname du pattern. Fix: separer pattern en dir_path + base_pattern,
  opendir(dir_path), match base_pattern contre les entrees, prefixer les
  matchs avec dir_path.

--------------------------------------------------------------------------------------------------------------------------------------------

# Unexported variables

- [ ] expand_raw (variables_expansion.c) : remplacer la boucle malloc/join/free
  par un accumulateur (buffer dynamique) ou un ft_strjoin_char dans libft.
  Actuellement : 1 malloc + 2 strjoin + 2 free par caractere de la string.

--------------------------------------------------------------------------------------------------------------------------------------------

# Variables

- [ ] Commandes et variable sur la meme ligne?
- [ ] a=1 b=2 cmd -> in cmd environment, disappear after, but are not expanded (it's done before)!
- [ ] a=1 b=2 -> In parent environment (but not yet exported)
- [ ] `a="1 2 3"; printf '<%s>\n' $a` except with `"$a"`, does not work
- [ ] Test assignment and command on a same line (w/ and w/o export)
- [ ] `_` shows up when we do `export` but it does not in bash

--------------------------------------------------------------------------------------------------------------------------------------------

# Redirections
- [ ] Weird redirections (1<, for heredocs as well 2<<...)
- [ ] Closed fds (the command can fail or have an unexpected behavior)
- [ ] Fd leaks
- [ ] Add more tests for redirections w/o commands
- [ ] TESTS: https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16
- [ ] Redirections of fds greater than 9 (cf. POSIX, but it can be implemented -> bash goes up to 256)

--------------------------------------------------------------------------------------------------------------------------------------------

# Heredocs

- [ ] Add manual tests for line numbers (ctrl-D, etc.)
- [ ] Problemes de lignes (cf. test wildcard)
- [ ] Compliance with global variable guidelines
- [ ] Taille du pipe buffer du pipe
        Le pipe a une taille max (65536 bytes = 64 Ko sous linux).
        Pablo ne pouvait lire que 1024 bytes pour sa premiere eval, donc on est pas mal nous.
        En collant un heredoc enorme, on remplit le pipe (write(fd[1], line, len)).
        Une fois plein, write() va se bloquer (block) en attendant que l'autre cote soit lu...
        Mais la commande n'etant pas lance, le minishell va freeze (deadlock).
        Parade 1: Tout garder en mémoire (gros char *, liste chaînée) au debut et ne creer et remplir le pipe qu'au moment du fork() juste avant l'exécution
        Parade 2: Faire un fork() pendant la collecte du heredoc : l'enfant lit le prompt et écrit dans le pipe, et le parent attend (pas compris)
 - [ ] Heredoc deadlock parade : la parade 1 (buffer mémoire d'abord, write dans le pipe juste avant fork) est plus simple à implémenter et plus robuste.
       La parade 2 (fork dédié pour la collecte) est plus "Unix idiomatique" mais ajoute un fork à gérer + un IPC.
       Pour un rendu fatigué, parade 1.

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

- add_word_to_cmd/grow_arrays (ast/words.c) : algorithme O(n²).
  Chaque ajout de mot realloc tout. Utiliser un dynamic array avec
  capacite doublante pour passer en O(n). Pas critique tant que les
  commandes sont courtes.

--------------------------------------------------------------------------------------------------------------------------------------------

# Tester

- [ ] Add tests with literal character '\n'
- [ ] Edge cases (Link in README)
- [ ] cd (all cases)
- [ ] Tests for line numbers (and maybe add a LINENO variable to test things)
- [ ] Est-ce qu'on teste les "pure assignments"?
- [ ] Manual tests
- [ ] Test (in pipes, child vs. parent, if line displays in non-interactive mode (misht))
- [ ] Cleanup

--------------------------------------------------------------------------------------------------------------------------------------------

# To review

- [ ] Volatile sig_atomic_t
- [ ] Comprendre pourquoi on utilise readline (et pas GNL?)
- [ ] A-t-on vraiment besoin de content ET segments?
- [ ] Ordre lexing des tokens (notamment une pipeline)
- [ ] All AST logic
- [ ] Env logic
- [ ] Execute, especially pipe (with the fd table)
- [ ] Variable expansions
- [ ] Wildcards (and little wildcards.md text)
- [ ] Redirs
- [ ] Heredocs

--------------------------------------------------------------------------------------------------------------------------------------------

# Could do

- [ ] Unclosed quotes (not required by subject) (else a la fin dans read_quoted_segment (tester en I, NI, heredoc))
- [ ] Symbolic links (cf. lstat)
- [ ] In env, bash shows `\E` and mish shows `^[` in variables like LESSTERMCAP

--------------------------------------------------------------------------------------------------------------------------------------------

# Won't do

- `bash -c`
- Script mode
- Positional parameters ($1...)
- Process ID of the current shell ($$)
- Aliases and .mishrc
- IFS
- Pipefail
- Noclobber redirections
- SHLVL becomes negative if it is INT_MAX in the parent shell
- cat <<-EOF (ignores tabs)
