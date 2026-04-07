# 1. La gestion de la mémoire (Le vrai cauchemar)

Contrairement aux variables $, où tu remplaces juste une string par une autre string, le wildcard modifie la taille de ton tableau argv.
Passer de ["ls", "*.c", NULL] à ["ls", "main.c", "utils.c", "parse.c", NULL] implique de :
- Créer une liste de tous les matchs.
- Compter le nouveau nombre total d'arguments.
- Malloc un nouveau char **.
- Recopier les anciens arguments qui n'étaient pas des wildcards.
- Insérer les nouveaux arguments générés par le wildcard.
- Free proprement l'ancien argv sans faire de double free ni de leaks.

# 2. Le piège des Quotes

Il va falloir que tu te souviennes si l'étoile était entre guillemets ou non.
Si l'utilisateur tape echo "*".c, tu ne dois pas l'étendre, car l'étoile est protégée.
Ça implique souvent d'avoir gardé une trace des quotes depuis le lexer, ou d'avoir un système de "tokens" intelligent.

# 3. Les redirections ambiguës (Ambiguous redirect)

Dans Bash, les wildcards marchent différemment pour les redirections.
echo hello > *.c : Si tu n'as qu'un seul fichier .c, Bash écrit dedans.
Mais si tu as plusieurs fichiers .c, Bash refuse et affiche : bash: *.c: ambiguous redirect.
Il va falloir gérer cette erreur spécifique !

# 4. L'algorithme de matching et ses edge-cases

La fonction récursive pour vérifier si la chaîne correspond est élégante, mais elle a des cas tordus :
- Les étoiles multiples : ***a**b* (ton algo peut exploser en temps d'exécution si tu le codes mal).
- Les fichiers cachés : echo * n'affiche pas les fichiers qui commencent par un .. Il faut faire echo .* explicitement.
