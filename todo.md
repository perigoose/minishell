					INTEGRATION PIPEX

a reutiliser : 
path resolution -> find_path et select_path peuvent rester le meme +-
execve error handling -> a garder

le reste doit etre adapter pour le nombre possiblement infini (oui vraiment) de pipes

					SPLIT DU PROJET
shell core :
input loop + signals
lexer
parser
executor
pipes et redirections

shell state :
environment variables
builtins
variable expansion
heredocs

separation entre les env internals et les forks/logique exec

