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
- [ ] https://claude.ai/chat/bc787681-a2df-47a2-828b-3330863d6c1b
- [ ] Syntax
- [ ] Fix gros probleme
- [ ] Various fixes (see below)
- [ ] Cleaning and leaks
- [ ] Mettre les fonctions utiles pour le futur dans ma libft
- [ ] BR
- [ ] Re-clean Claude: naming conventions (fonctions harmonisees, pluriel/singulier, ordre des arguments dans les fonctions)
- [ ] Re-clean Claude: error handling (mostly malloc, ft_strjoins, itoa non proteges)
- [ ] Harmonize exit codes in error functions (0, exit code...)
- [ ] Tester (including mish_only and readme edge cases)
- [ ] Check comments on the 2 PRs
- [ ] Review README

--------------------------------------------------------------------------------------------------------------------------------------------

# Syntax

- [ ] Work in mish, not in bash:
- [ ] Simple parentheses
- [ ] Multiple parentheses `(((ls)))`
- [ ] Quotes: else a la fin dans read_quoted_segment (tester en I, NI, heredoc)
- [ ] Tester
- [ ] Cleanup
- [ ] Unclosed quotes (not required by subject)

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
- [ ] expand_raw (variables_expansion.c) : remplacer la boucle malloc/join/free
  par un accumulateur (buffer dynamique) ou un ft_strjoin_char dans libft.
  Actuellement : 1 malloc + 2 strjoin + 2 free par caractere de la string.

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

--------------------------------------------------------------------------------------------------------------------------------------------

# BR

Je travaille sur un minishell en C (projet 42). On fait une review fichier par fichier en suivant le flow d'exécution depuis le main. On corrige les bugs, leaks, clean code et naming au fur et à mesure.

## Fichiers reviewés et fixés

1. **main.c** — OK, rien à changer
2. **repl/utils.c** — init_minishell, read_line_interactive, read_line_non_interactive, set_shlvl (leak ft_itoa fixé, protection SHLVL NULL)
3. **repl/repl.c** — shell_repl, parse_and_execute_line (leaks tokens/ast identifiés, ownership: le caller free line)
4. **Fonctions de free** — écrites: free_tokens, free_ast, free_cmd, free_redirs, free_segments, free_segment_array, free_array
5. **lexer/lexer.c** — refacto try_operator || chain, ajout tab handling, pointeur last pour add_token_back (pas encore implémenté)
6. **lexer/control_operators.c** — renommé is_* → try_*, retournent int
7. **lexer/redir_operators.c** — idem
8. **lexer/words.c** — lex_word, fix boucle infinie tabs, ft_strchr("<>|&() \t'\"") partout, BUF_SIZE 1024
9. **lexer/words_utils.c** — new_segment, add_segment_back, join_segments, free_segments — OK
10. **env/init.c** — new_env_var, add_env_var_back, init_env, free_env (renommé), set_env_var — OK
11. **env/utils.c** — get_env_var, get_env_var_value, remove_env_var (refacto double pointeur), env_list_to_array (bug i++ hors du if fixé, count_exported_env_var extrait), env_remove strncmp +1 fixé
12. **env/prompt.c** — get_display_path (prefix match fixé, fallback getcwd "."), build_prompt (leaks fixés avec ft_strjoinfree, BOTH pour cwd et ft_itoa)
13. **ast/branches.c** — EN COURS

## Conventions établies

- Chaque free_xxx libère l'objet lui-même (pas juste son contenu)
- Nommage segments : free_segment (un noeud), free_segments (liste chaînée), free_segment_array (tableau)
- t_word_segment renommé en t_segment
- Ownership : le caller free ce qu'il a alloué
- Nommage env : new_env_var, add_env_var_back, get_env_var, set_env_var, remove_env_var, free_env
- Nommage lexer : try_pipe, try_or, try_and, try_redir_in, etc.
- ft_strjoinfree ajouté à libft avec enum S1, S2, BOTH
- AST : lhs pour le noeud gauche courant, op pour l'opérateur dans les attach_*

## État de branches.c (AST)

On a refactoré :
- `parser` (ex parse_and_or) : boucle avec attach_and_or
- `parse_pipeline` : boucle avec attach_pipe
- `parse_parentheses` : dispatch vers parse_group ou parse_simple_cmd
- `parse_group` : gère l'intérieur des parenthèses, leak fixé

On était sur le point d'ajouter un **syntax_check** (validation des tokens entre lexer et parser) pour gérer les cas comme `|`, `||`, `()`, `> |`, `echo |`, etc. Un premier draft a été proposé (syntax_check.c avec check_token_pair) mais pas encore intégré. Le user s'est perdu dans son code à ce stade.

## Prochaines étapes (dans l'ordre)

1. **Stabiliser branches.c** — vérifier le code actuel du user, intégrer les refactos proprement
2. **Écrire et intégrer syntax_check.c** — validation des tokens avant le parser
3. **Review ast/leaves.c** (parse_simple_cmd)
4. **Review ast/redirs.c** (handle_redir_token, new_redir)
5. **Review ast/words.c** (handle_word_or_quoted_or_left_paren_token, grow_arrays)
6. **Review ast/utils.c** (new_node, is_control_operator_token, etc.)
7. **Review execute/** — dispatch, exec_command, exec_pipeline, exec_and_or, exec_builtins, executor_child, redirections
8. **Review expansion/** — variables_expansion, wildcards
9. **Review builtins/** — cd, echo, env, exit, export, pwd, unset
10. **Review heredoc.c, signals.c**
11. **Pass final** : malloc fail checks, dernier nettoyage

## Bugs identifiés mais pas encore fixés

- resolve_path dans executor_child.c : `path_var + 5` → supprimer le +5 (FIXÉ dans la discussion mais vérifier le code actuel)
- sort_env dans export_utils.c : comparaison avec i_len faussée
- `&` seul dans le lexer : tombe dans aucun try_* → token vide silencieux
- add_token_back O(n²) : pointeur last discuté mais pas implémenté
- Alignement readline/ANSI : cosmétique, à voir en cleaning final

Je joins tout mon code source à jour en pièces jointes.
