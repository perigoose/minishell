*This project has been created as part of the 42 curriculum by perigoose & sthirry.*

# Minishell

## Description

## Instructions

## Resources

# For us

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
