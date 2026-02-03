# Shell specs

https://pubs.opengroup.org/onlinepubs/9799919799/

Shell = command language interpreter

## Single quotes

- On ne peut pas mettre de SQ dans des SQ.

## Double quotes

- DQ = SQ avec exceptions:
    - $
        - ${} parameter expansion
        - $() command substitution
        - $(()) arithmetic evaluation
        - ne fonctionne pas avec les dollars-SQ $''

    - `` = an another way of doing command substitutions
    - \ = escape character

- DQ dans des DQ -> unspecified ! Bash just treats it as 2 different sets of quotes.

## Dollar single quotes

dollar-SQ = SQ + interpretation des escape characters \

## Positional parameters

- e.g. $9 or ${45}
- they start at $1 ($0 = command name)
- if several digits, must use braces

## Word expansion

Attention, il y a potentiellement un ordre dans l'expansion des mots.

## Tilde

Le tilde ne peut pas etre suivi de n'importe quoi.


## Parameter expansion

Le word n'est expanse que si utilise (tilde, paramètres, commandes, arithmétique, quote removal).

## Command substitution

- Command is ran in a subshell and what it gives on its stdout then replaces the $(substitution).
- Final \n is removed
- Ne pas utiliser les backquotes ``

## Redirections

```sh
[n] opérateur mot
```

- Échec d’ouverture/création → redirection échoue → erreur shell.

### In <

- Default fd = 0
- Erreur si fichier absent

### Out >

- Default fd = 1
- Tronque le fichier si existant, sinon il le cree

### Append >>

- Cree le fichier si inexistant

### Heredocs

```sh
[n]<<EOF
contenu
EOF
```

- Jusqu'a ce que EOF soit SEUL sur la ligne
- <<- pour enlever les tabulations de debut de ligne
- affiche $PS2 avant chaque ligne

### Duplications

- En lecture : <&
- En ecriture : >&

## Commandes

```sh
[assignments/redirections]* [command [args/redirections]*]
```

- La première expansion qui n’est ni redirection ni assignment devient command name. Les mots suivants sont des arguments.

## Ordre de traitement

1) Sauvegarder redirections et assignments
2) Identifier le command name après expansions
3) Appliquer les redirections
4) Appliquer les assignments → expansions (~, variables, commandes, arithmétique, quotes)



2.9 Shell Commands
2.9.1 Simple Commands
2.9.1.1 Order of Processing
2.9.1.2 Variable Assignments
2.9.1.3 Commands with no Command Name
2.9.1.4 Command Search and Execution
2.9.1.5 Standard File Descriptors
2.9.1.6 Non-built-in Utility Execution
2.9.2 Pipelines
2.9.3 Lists
2.9.3.1 Asynchronous AND-OR Lists
2.9.3.2 Sequential AND-OR Lists
2.9.3.3 AND Lists
2.9.3.4 OR Lists
2.9.4 Compound Commands
2.9.4.1 Grouping Commands
2.9.4.2 The for Loop
2.9.4.3 Case Conditional Construct
2.9.4.4 The if Conditional Construct
2.9.4.5 The while Loop
2.9.4.6 The until Loop
2.9.5 Function Definition Command

2.10 Shell Grammar
2.10.1 Shell Grammar Lexical Conventions
2.10.2 Shell Grammar Rules

2.11 Job Control

2.12 Signals and Error Handling

2.13 Shell Execution Environment

2.14 Pattern Matching Notation
2.14.1 Patterns Matching a Single Character
2.14.2 Patterns Matching Multiple Characters
2.14.3 Patterns Used for Filename Expansion

## Questionnements
- Necessaire:
    - Heredocs
    - unset (=> mettre les variables du shell quelque part en memoire ? ou n'utiliser unset que pour les variables d'environnement ?)
    - redirections (que faire si fichier n'existe pas)

- Probablement necessaire:
    - si $ suivi d'un caractere invalide (genre >), syntax error
    - si $ suivi de caracateres alphanum mais que ca expand a rien, beh ca expand a rien !
    - si $ suivi de rien, caractere litteral
    - assignement et commande sur la meme ligne
    - commandes avec sauts de lignes ?
    - fd fermes → la commande peut échouer ou se comporter de manière non conforme

- Je sais pas:
    - dollar-SQ: $'' (probablement pas car impose l'utilisation de backslash dans sa logique, qui ne nous est pas demande)
    - variable expansions sans {} (e.g. $USER)
    - quotes de quotes
    - cd -
    - redirections sans commandes 1>&2 (mais selon bash, c'est execute dans un subshell), conduit a un exit code de 0

- Pas necessaires (mais pourraient etre sympas):
    - Positional parameters (dont $0)
    - ~ (mais attention car ne peut pas etre suivi de n'importe quoi)

- Probablement pas necessaire:
    - expansion de parametres complexe (e.g. ${parameter-word})

- Pas necessaires:
    - IFS
    - {1..3}, {1,2,3}
