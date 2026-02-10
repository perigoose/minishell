# Shell specs

- https://chatgpt.com/c/6983b8f9-2150-832c-837a-a16c805ae49f
- SOURCE: https://pubs.opengroup.org/onlinepubs/9799919799/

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

1) Scan for redirections and assignments (nothing executed yet) (and variables?)
2) Identify the command name (= 1st non-redir/assign), expands it if necessary
   - seems to work for 1 word but not more e.g. 'ls' vs. 'ls -a')
   - if no word, no command
3) Applies redirections
4) Expansions (~, variables, commands, arithmetic, quotes)
5) A priori, l'affectation viendrait en dernier (d'ou a=1 echo $a qui ne renvoie rien)

## Variable assignements

- Si elles ne sont pas seules sur la ligne (e.g. suivies d'une commande), elles sont exportees au processus enfant, mais pas dans le shell courant !
- N'existent dans le shell courant que si elles sont seules sur la ligne.

## Commands with no command name ?

- redirections are executed, in a subshell -> no effect on current shell
- redirection failure => error and exit code > 0

## Command search and execution

### Search order

if no '/':
    1) builtins
    2) functions
    3) other commands (with PATH, error 127 if not found)

else: execute /path/to/command

### Execution

Long story short: il y a deux moyens d'executer une commande, mais nous a priori on va utiliser exec.
Exec fait un fork et va dans un processus fils. Mais qu'advient-il du shell dans ce cas ?

### Pipes

- Pipes are created before redirections

#### Exit status of a pipe

| pipefail | `!` | exit status                  |
| -------- | --- | ---------------------------- |
| off      | non | dernier cmd                  |
| off      | oui | inverse du dernier           |
| on       | non | dernier cmd en erreur        |
| on       | oui | inverse (au niveau pipeline) |

Mais probablement pas necessaire de l'implementer.

## && and ||

- Same priority
- Left to right
- Exit status = last executed
- a && b -> si a fail, b ne s'execute pas (contrairement a | et ||)

# &

- Send to background

## TODO

- Gerer les fuites / erreurs partout dans le lexer et le parser

## Questions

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
    - dot (.)
    - `command` `redir` `end of command` (e.g. `echo lucas > 1 russier`)
    - multiple redirections (e.g. `echo lucas > 1 > 2`)

- Je sais pas:
    - dollar-SQ: $'' (probablement pas car impose l'utilisation de backslash dans sa logique, qui ne nous est pas demande)
    - variable expansions sans {} (e.g. $USER)
    - quotes de quotes
    - cd -
    - redirections sans commandes 1>&2 (mais selon bash, c'est execute dans un subshell), conduit a un exit code de 0
    - variables classiques e.g. a = 2 ()
    - open bash, vim, less ?
    - `-`

- Pas necessaires (mais pourraient etre sympas):
    - Positional parameters (dont $0)
    - ~ (mais attention car ne peut pas etre suivi de n'importe quoi)

- Probablement pas necessaire:
    - expansion de parametres complexe (e.g. ${parameter-word})
    - pipefail
    - !

- Pas necessaires:
    - IFS
    - {1..3}, {1,2,3}
