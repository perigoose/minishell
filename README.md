# Minishell (a.k.a. mish)

![Language: C99](https://img.shields.io/badge/Language-C_99-00599c)
![Comptatible OS: Linux, macOS](https://img.shields.io/badge/Compatible_OS-Linux%2C%20macOS-FF8C00)
[![Tests](https://img.shields.io/badge/tests-2000+%20passing-brightgreen)](https://github.com/Abblix/Oidc.Server/tree/master/Abblix.Oidc.Server.UnitTests)
[![GitHub last commit](https://img.shields.io/github/last-commit/perigoose/philosophers)](https://github.com/perigoose/philosophers/commits)
[![License: MIT](https://img.shields.io/badge/license-MIT)](LICENSE.md)
[![42 Project](https://img.shields.io/badge/license-MIT)](Intra_website)

## TODO

- [ ] Ajouter info sur les tests (avec un badge ?)
- [ ] Ajouter dependencies (dont libft)

A small POSIX-ish shell in C.
Tested against `bash 5.3`.

## Description

**42 project:** reimplement a subset of `bash`. The goal is to get hands-on with
the full pipeline of an interpreted language (lex, parse, expand, execute)
and the Unix primitives a shell relies on (`fork`, `execve`, `pipe`, `dup2`,
signals).

**Supported:**

- pipes,
- redirections (`<`, `>`, `>>`, `<<`, can be prepended by 0, 1 or 2),
- variable expansion,
- signals,
- `&&` / `||` (with parentheses for precedence)
- wildcards,
- and 7 builtins (`cd`, `echo`, `env`, `exit`, `export`, `pwd`, `unset`).

## Instructions

### Mish

Two setup steps, for an improved experience:

1. Add `set bracketed-paste-enabled off` to your `~/.inputrc`.
   Bracketed paste is a `readline` feature not implemented in mish.
   Without disabling it, multi-line paste breaks input.

2. Symlink the binary so the tester finds it on `$PATH`: `ln -s "$PWD/minishell" ~/.local/bin/mish`.

```sh
# Build
make

# Run
mish

# or if you have not setup the symlink
./minishell
```

### Tests

**Automated:** `./tester/aa_tester.sh`
**Manual :** `tester/manual_tests/signals.sh`

```sh
# Clone and launch automated tester
make clone_tester

./tester/aa_tester.sh [-sav] [test_name]

# [-s] stop on fail
# [-a] show all (default: only failures)
# [-v] run with valgrind (for memory and fd leaks)
# [test_name] to run a specific test suite (and_or, builtin_cd_pwd, builtin_echo,
#   builtin_exit, heredoc, pipe, redir, syntax, variable, wildcard)
```

## Architecture

**Flow:** input -> lexer -> parser (AST) -> expander -> executor

| Stage    | Directory        | Role                                                           |
|----------|------------------|----------------------------------------------------------------|
| Lexer    | `src/lexer/`     | Tokenize raw input. Quote and segment aware.                   |
| AST      | `src/ast/`       | AST parser. Tree of `PIPE` / `AND` / `OR` / `CMD` nodes.       |
| Expander | `src/expansion/` | `$VAR` resolution, splitting, wildcards.                       |
| Executor | `src/execute/`   | Walk AST, fork for externals/pipelines, wire pipes and redirs. |

```sh
# tree -L1 src/
src
├── ast         # AST parser, build tree of PIPE/AND/OR/CMD nodes
├── builtins    # cd, echo, env, exit, export, pwd, unset
├── env         # environment storage, envp rebuild for execve
├── errors      # centralized error reporting
├── execute     # walk AST, fork, wire pipes and redirections
├── expansion   # $VAR resolution, splitting, wildcards
├── free        # centralized allocation freeing
├── heredoc     # heredoc collection (interactive/non-interactive)
├── lexer       # tokenize raw input, quote and segment aware
├── main.c      # entry point
├── repl        # read-eval-print loop (readline wrapper) + init shell + build prompt
├── signals     # parent/child signal disposition
├── syntax      # pre-execution syntax checks
└── wildcards   # glob matching with quote tracking
```

## Design notes

**Parentheses don't spawn subshells.** They group precedence for `&&` / `||`,
but side effects (`cd`, `export`, `exit`) affect the parent shell. Diverges
from bash.

**Variable prefix on direct builtins is dropped.** `FOO=bar export FOO`
leaves `FOO` unset (bash sets it). A proper fix requires save/restore around
the builtin. Prefix assignments work correctly in pipes and for externals.

## Known limitations

### Not implemented

- `bash -c` and script mode (but there is a non-interactive mode, you can pipe stuff into mish)
- Positional parameters (`$1`, `$2`, ...)
- Special variables `$$` and `$_`
- IFS-based word splitting
- Aliases and `.mishrc`
- `pipefail`
- `noclobber`
- `<<-` heredoc (tab stripping)
- Symlink-aware `cd` (no `lstat` logic)
- Subshells

### Behavior differences vs. bash

- Unclosed quotes / parentheses are not detected pre-execution
- `&`, `;`, `\` are rejected at the lexer level
- Parentheses can only group `||` / `&&`, anything else is rejected
- `SIGQUIT` does not display the process group

### Untested under resource exhaustion

- Low fd budget (`ulimit -n 15`)
- Allocation failures (e.g. `LD_PRELOAD`'d failing `malloc`)

## Resources

### Readings

- [Bash Manual](https://www.gnu.org/software/bash/manual/html_node/index.html)
- [POSIX: shell command language](https://pubs.opengroup.org/onlinepubs/9799919799/)
- [Bash features](https://www.gnu.org/software/bash/manual/html_node/index.html#SEC_Contents)
- [Abstract Syntax Tree](https://keleshev.com/abstract-syntax-tree-an-example-in-c/)
- [Simple but Powerful Pratt Parsing](https://matklad.github.io/2020/04/13/simple-but-powerful-pratt-parsing#From-Precedence-to-Binding-Power)
- [A minishell guide](https://harm-smits.github.io/42docs/projects/minishell)

### Videos

- [AST (Core Dumped)](https://www.youtube.com/watch?v=0c8b7YfsBKs)
- [Tokenization](https://www.youtube.com/watch?v=V77J9l8N-P8)

### Testing

- [Minishell tester](https://github.com/LucasKuhn/minishell_tester?tab=readme-ov-file) (inspired us for our own tester)
- [Edge cases](https://swift-healer-09e.notion.site/Minishell-Edge-Cases-WIP-19070ced3da3808ca44ec22ec5e41436)
