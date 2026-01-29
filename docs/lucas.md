# TODO

## 1. Lexer -> OK

## 2. Parser → AST

* Transform: Token list -> AST
* Node types: CMD, PIPE, AND, OR, GROUP, REDIR
* Operator precedence: () > redir > | > && || > words
* Parentheses create a GROUP sub-tree

## 3. Expansion (variables + wildcards)

* WORD → expand variables and wildcards
* DOUBLE_QUOTED → expand variables only
* SINGLE_QUOTED → literal, no expansion

## 4. Execution

* Execute AST recursively:

```
exec(node):
  if CMD: exec_cmd(node)
  if PIPE: exec_pipe(left, right)
  if AND: exec(left) == 0 ? exec(right) : return status
  if OR: exec(left) != 0 ? exec(right) : return status
  if GROUP: exec(child)
```

* Redirections handled in CMD before fork
* Parentheses control priority only, no subshell
