# INTEGRATION PIPEX

## A reutiliser : 
- path resolution -> find_path et select_path peuvent rester le meme +-
- execve error handling -> a garder

-> Le reste doit etre adapte pour le nombre possiblement infini (oui vraiment) de pipes

# SPLIT DU PROJET

## Shell core (Lucas)
- [ ] input loop + signals
- [ ] lexer
- [ ] parser
- [ ] pipes et redirections / AST (for BONUS)
- [ ] executor

## Shell state (Sebastien)
- [ ] environment variables
- [ ] builtins
- [ ] variable expansion
- [ ] heredocs

-> Separation entre les env internals et les forks/logique exec
