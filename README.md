# Minishell

[![42](https://img.shields.io/badge/project-black?logo=42&logoColor=white)](https://42.fr/en)
[![C99](https://img.shields.io/badge/Language-C_99-00599c)](https://en.wikipedia.org/wiki/C99)
![OS](https://img.shields.io/badge/Compatible_OS-Linux%2C%20macOS-FF8C00)
[![CI](https://github.com/perigoose/minishell/actions/workflows/ci.yml/badge.svg)](https://github.com/perigoose/minishell/actions/workflows/ci.yml)
[![CI](https://img.shields.io/github/actions/workflow/status/perigoose/minishell/ci.yml?branch=main&label=CI)](https://github.com/perigoose/minishell/actions/workflows/ci.yml)
[![Tests](https://img.shields.io/github/actions/workflow/status/perigoose/minishell/ci.yml?branch=main&label=tests&logo=github&logoColor=white)](https://github.com/perigoose/minishell/actions/workflows/ci.yml)
[![GitHub last commit](https://img.shields.io/github/last-commit/perigoose/minishell)](https://github.com/perigoose/minishell/commits)
[![License](https://img.shields.io/badge/License-MIT-blue)](LICENSE)
[![License](https://img.shields.io/github/license/perigoose/minishell)](LICENSE)

A small POSIX-ish shell in C.
Tested against `bash 5.3`.

## Description

Reimplement a subset of `bash`. The goal is to get hands-on with the full pipeline of an interpreted language (lex, parse, expand, execute) and the Unix primitives a shell relies on (`fork`, `execve`, `pipe`, `dup2`, signals).

**Supported:**

- Pipes
- Redirections (`<`, `>`, `>>`, `<<`, can be prepended by 0, 1 or 2)
- Variable expansion
- Signals
- `&&` / `||` (with parentheses for precedence)
- Wildcards
- 7 builtins (`cd`, `echo`, `env`, `exit`, `export`, `pwd`, `unset`).

## Requirements

- [GNU readline](https://en.wikipedia.org/wiki/GNU_Readline)
  - Debian/Ubuntu: `sudo apt install libreadline-dev`
  - macOS: `brew install readline` (the system library is libedit, which lacks some functions)
- [Libft](https://github.com/perigoose/libft): our homemade reimplementation of libc, added as a git submodule (fetched automatically by `make`)

## Usage

```sh
# Build
make

# Run
./minishell
```

### Tests

**Automated:** `./tests/tester.sh`
**Manual:** `tests/manual_tests/signals.sh`

```sh
# Launch automated tests

./tests/tester.sh [-sav] [test_name]

# Tester flags:
#   [-s] stop on fail
#   [-a] show all (default: only failures)
#   [-v] run with valgrind (for memory and fd leaks)
#   [test_name] run a specific test suite

# Test suites:
#   - and_or
#   - builtin_cd_pwd
#   - builtin_echo
#   - builtin_exit
#   - heredoc
#   - pipe
#   - redir
#   - syntax
#   - variable
#   - wildcard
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
├── main.c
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
- Tilde expansion (only `cd ~` is supported)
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
