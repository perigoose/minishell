*This project has been created as part of the 42 curriculum by lrussier.*

# Minishell

## Description

[TO COMPLETE]

## Instructions

1. Compile the minishell with `make`

2. [REPHRASE] Add `set bracketed-paste-enabled off` to `~/.inputrc`. This is the config file for readline.
   This prevents bracketed paste, which is a feature not implemented in our minishell and prevent multi-line pasting.
   With bracketed-paste-enabled, we cannot do multi-line commands properly in our shell.

3. To run tests properly with `./tester/aa_tester.sh`, you need to add a symlink to minishell in your `.local/bin` first. (check if it's the same path on Linux)

## Technical notes

- Parentheses are supported as grouping for `&&` and `||` operator precedence,
but do not spawn a subshell. Side effects from grouped commands (cd, export,
exit, etc.) affect the parent shell, which differs from bash.
- This minishell was tested against `bash 5.3`

## Resources

### Readings
- [Bash Manual](https://www.gnu.org/software/bash/manual/html_node/index.html)
- [A minishell guide](https://harm-smits.github.io/42docs/projects/minishell)
- [Abstract Syntax Tree](https://keleshev.com/abstract-syntax-tree-an-example-in-c/)
- [Simple but Powerful Pratt Parsing](https://matklad.github.io/2020/04/13/simple-but-powerful-pratt-parsing#From-Precedence-to-Binding-Power)
- [POSIX: shell command language](https://pubs.opengroup.org/onlinepubs/9799919799/)
- [Bash features](https://www.gnu.org/software/bash/manual/html_node/index.html#SEC_Contents)

### Testing
- [Minishell tester](https://github.com/LucasKuhn/minishell_tester?tab=readme-ov-file) (we use a tweaked version of this tester)
- [Edge cases](https://swift-healer-09e.notion.site/Minishell-Edge-Cases-WIP-19070ced3da3808ca44ec22ec5e41436)

### Videos
- [AST (Core Dumped)](https://www.youtube.com/watch?v=0c8b7YfsBKs)
- [Tokenization](https://www.youtube.com/watch?v=V77J9l8N-P8)

### Nice projects
- [Swoorup/mysh](https://github.com/Swoorup/mysh?tab=readme-ov-file)
- [LordMikkel/Minishell](https:/github.com/LordMikkel/Minishell)

## AI USE

[TO COMPLETE]

## Known limitations

Variable assignments prefixing a builtin are not applied when the builtin runs
directly in the shell (no pipe).
Example:

```sh
FOO=bar export FOO
# mish: FOO unset
# bash: FOO="bar"
```

This is a deliberate simplification to avoid polluting the shell's environment.
A proper fix would require save/restore logic around the builtin invocation.

In pipes and for external commands, prefix assignments work correctly:

```sh
FOO=bar env | grep FOO
# both shells: FOO=bar

```

- Explain why it does not work
a=1 env | grep a=

- Explain why it does not work
a=1 printenv a

- Explain why it does not work
a=1 env | grep ^a= || echo 'nothing'
echo $a
export b=parent
b=child env | grep ^b=
echo $b
FOO=bar export FOO
echo $FOO

# Won't do (add to README)

- word splitting based on IFS (a="1 2 3" prints on multiple line)
- `bash -c`
- Script mode
- Positional parameters ($1...)
- Process ID of the current shell ($$)
- Aliases and .mishrc
- IFS
- Pipefail
- Noclobber redirections
- Unlike bash, SHLVL becomes negative if it is INT_MAX in the parent shell
- Unlike bash, SHLVL can be negative and has no upper limit
- cat <<-EOF (ignores tabs)
- Tester dup/pipe/open/fork en mettant ulimit -n 20 par exemple
- Tester avec un malloc qui randomly fail (ou allocateur hook LD_PRELOAD ou en allouant des TB)
- Could do: print process group when doing SIGQUIT
- Symbolic links (cf. lstat)
- $_
- word-splitting
- we don't check for unclosed quotes / parentheses
- &, ; and \ are automatically rejected
- parentheses can only group || and &&, or are rejected
