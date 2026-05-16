# High-level TODO

- [ ] Final checks
        - [ ] Add one-line descriptions and review everything
        - [ ] Norminette
        - [ ] Remove unauthorized files
        - [ ] Makefile (explicitly mention files, pull tester)
        - [ ] zz
        - [ ] Tests manuels en interactif
        - [ ] Pass tester on macOS && linux
        - [ ] README

--------------------------------------------------------------------------------------------------------------------------------------------

# TODO

- [ ] Fix exit
- [ ] Last quote detection in read_quoted_segment? (else a la fin) -> tester en I, NI, heredoc
- [ ] Harmonize error messages + make them descriptive + check propagated properly
- [ ] Harmonize exit codes in error functions (0, exit code...)
- [ ] Harmonize all names (func, types, files, tok, seg, sing/plur, args order in funcs
- [ ] Make sure function declarations are identical to definitions
- [ ] There are many if checks for !var, !*var... Some are probably redundant and to remove

--------------------------------------------------------------------------------------------------------------------------------------------

# Tester

- [ ] Repasser un coup de misht -v
- [ ] Redirections: more w/o commands, edge cases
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
- SHLVL becomes negative if it is INT_MAX in the parent shell
- cat <<-EOF (ignores tabs)
- Tester dup/pipe/open/fork en mettant ulimit -n 20 par exemple
- Tester avec un malloc qui randomly fail (ou allocateur hook LD_PRELOAD ou en allouant des TB)
- Could do: print process group when doing SIGQUIT
- Symbolic links (cf. lstat)
