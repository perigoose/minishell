# High-level TODO

- [ ] Final
        - [ ] Norminette
        - [ ] Remove unauthorized files
        - [ ] Makefile (explicitly mention files, pull tester)
        - [ ] zz
        - [ ] Tests manuels en interactif
        - [ ] Pass tester on macOS && linux
        - [ ] README

--------------------------------------------------------------------------------------------------------------------------------------------

# Redirections

- [ ] 0,1,2>
- [ ] 3+> -> syntax error
- [ ] Redirections of fds greater than 9 (not POSIX, but bash: 256)
- [ ] Weird: 1<, 1<<, 2<, 1<<, 2<<...
- [ ] Closed fds (command can fail or have a UB)
- [ ] Tests: Check that we actually test fd leaks
- [ ] Tests: more redirections w/o commands
- [ ] Tests: https://copyconstruct.medium.com/bash-redirection-fun-with-descriptors-e799ec5a3c16
- [ ] Tests: edge cases

--------------------------------------------------------------------------------------------------------------------------------------------

# Variables

- [ ] expand_raw (variables_expansion.c) : remplacer la boucle malloc/join/free
  par un accumulateur (buffer dynamique) ou un ft_strjoin_char dans libft.
  Actuellement : 1 malloc + 2 strjoin + 2 free par caractere de la string.
- [ ] Commandes et variable sur la meme ligne?
- [ ] a=1 b=2 cmd -> in cmd environment, disappear after, but are not expanded (it's done before)!
- [ ] a=1 b=2 -> In parent environment (but not yet exported)
- [ ] `a="1 2 3"; printf '<%s>\n' $a` except with `"$a"`, does not work
- [ ] Test assignment and command on a same line (w/ and w/o export)
- [ ] `_` shows up when we do `export` but it does not in bash

--------------------------------------------------------------------------------------------------------------------------------------------

# Builtins

- [ ] Review

--------------------------------------------------------------------------------------------------------------------------------------------

# Signals

- [x] Heredoc: Signal should use sigaction
- [x] ^D after signal
- [ ] SA_RESTART or 0 ?
- [ ] Illegal macros to remove?
- [ ] ^C: line number not updated
- [ ] ^C: exit status only updated after another line
- [ ] ^C on sleep 10 gives a double prompt
        -> not anymore apparently (because of illegal macros?)
        -> fork not closed? (https://42born2code.slack.com/archives/CMX2R5JSW/p1681215508224769)
- [ ] Could do: print process group when doing SIGQUIT

--------------------------------------------------------------------------------------------------------------------------------------------

# TODO

- [ ] Last quote detection in read_quoted_segment? (else a la fin dans read_quoted_segment (tester en I, NI, heredoc))
- [ ] Compliance with global variable guidelines
- [ ] Harmonize error messages and make sure they're propagated properly (some are not very descriptive)
- [ ] Harmonize all names: functions, types, files, tok, seg, singular/plural, order of args in funcs... and make sure function declarations are identical to definitions
- [ ] Harmonize exit codes in error functions (0, exit code...)
- [ ] Tester dup/pipe/open/fork en mettant ulimit -n 20 par exemple
- [ ] Tester avec un malloc qui randomly fail (ou allocateur hook LD_PRELOAD ou en allouant des TB)
- [ ] There are many if checks for !var, !*var... Some are probably redundant and to remove
- [ ] add_word_to_cmd/grow_arrays (ast/words.c) : algorithme O(n²).
        Chaque ajout de mot realloc tout. Utiliser un dynamic array avec capacite doublante pour passer en O(n).
        Pas critique tant que les commandes sont courtes.

--------------------------------------------------------------------------------------------------------------------------------------------

# Tester

- [ ] Big heredoc on our tempfile (pipe could only do 64 Ko)
- [ ] Tests with literal character '\n'
- [ ] cd (all cases)
- [ ] Tests for line numbers (with LINENO?)
- [ ] Est-ce qu'on teste les "pure assignments"?
- [ ] Helgrind ?
- [ ] --trace-children=yes
- [ ] zz / zz_edge / mish_only
- [ ] Manual tests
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
