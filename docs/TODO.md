# INTEGRATION PIPEX

## A reutiliser :

- path resolution -> find_path et select_path peuvent rester le meme +-
- execve error handling -> a garder

-> Le reste doit etre adapte pour le nombre possiblement infini (oui vraiment) de pipes

# SPLIT DU PROJET

## Shell core (Lucas)

- [ ] input loop + signals
- [x] lexer
- [x] parser / AST (bonus)
- [ ] pipes et redirections
- [ ] executor
- [ ] wildcard (bonus)

## Shell state (Sebastien)

- [ ] environment variables
- [ ] builtins
- [ ] variable expansion
- [ ] heredocs
