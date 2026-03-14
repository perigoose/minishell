*This project has been created as part of the 42 curriculum by lrussier & sthirry.*

# Minishell

## Description

## Instructions

1. Compile the minishell with `make`

2. Add `set bracketed-paste-enabled off` to `~/.inputrc`. This is the config file for readline.
   This prevents bracketed paste, which is a feature not implemented in our minishell and prevent multi-line pasting.

## Resources

### Readings
- [A minishell guide](https://harm-smits.github.io/42docs/projects/minishell)
- [Abstract Syntax Tree](https://keleshev.com/abstract-syntax-tree-an-example-in-c/)
- [Simple but Powerful Pratt Parsing](https://matklad.github.io/2020/04/13/simple-but-powerful-pratt-parsing#From-Precedence-to-Binding-Power)
- [POSIX: shell command language](https://pubs.opengroup.org/onlinepubs/9799919799/)
- [Bash features](https://www.gnu.org/software/bash/manual/html_node/index.html#SEC_Contents)

### Testing
- [Edge cases](https://swift-healer-09e.notion.site/Minishell-Edge-Cases-WIP-19070ced3da3808ca44ec22ec5e41436)
- [Minishell tester](https://github.com/LucasKuhn/minishell_tester?tab=readme-ov-file) (we use a tweaked version of this tester)

### Videos
- [AST (Core Dumped)](https://www.youtube.com/watch?v=0c8b7YfsBKs)
- [Tokenization](https://www.youtube.com/watch?v=V77J9l8N-P8)

### Nice projects
- [Swoorup/mysh](https://github.com/Swoorup/mysh?tab=readme-ov-file)
- [LordMikkel/Minishell](https:/github.com/LordMikkel/Minishell)

# Working with git & github

## How to work on something new
- `git switch main`
- `git pull`
- `git branch new-branch`
- `git switch new-branch`
- And to keep things clean, you can delete your old already-merged branches with `git branch -d old-branch` (use `-D` if git is blocking you)

## How to deal with the git submodule (libft)

### When
- When cloning the repo

### How
- `git submodule update --init --recursive`

## How to do a rebase

### When
- BEFORE opening a pull request (because I need to know how you want to handle conflicts if there are any).
- And BEFORE merging, if your branch becomes outdated between opening the PR and merging it.

### How
- Open the `minishell` project in VS Code
- Open a terminal in VS Code
- `git rebase origin/main your-branch`
- Resolve conflicts
- `git rebase --continue` (I'm not sure, but I don't think `git add .` is needed beforehand)
- `git push --force`
- DONE ! You can check with `git log --oneline`
