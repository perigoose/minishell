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

## Tilde

Le tilde ne peut pas etre suivi de n'importe quoi.

## Parameter expansion

2.6.2 Parameter Expansion
2.6.3 Command Substitution
2.6.4 Arithmetic Expansion
2.6.5 Field Splitting
2.6.6 Pathname Expansion
2.6.7 Quote Removal

2.7 Redirection
2.7.1 Redirecting Input
2.7.2 Redirecting Output
2.7.3 Appending Redirected Output
2.7.4 Here-Document
2.7.5 Duplicating an Input File Descriptor
2.7.6 Duplicating an Output File Descriptor
2.7.7 Open File Descriptors for Reading and Writing

2.8 Exit Status and Errors
2.8.1 Consequences of Shell Errors
2.8.2 Exit Status for Commands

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

- Probablement necessaire:
    - si $ suivi d'un caractere invalide (genre >), syntax error
    - si $ suivi de caracateres alphanum mais que ca expand a rien, beh ca expand a rien !
    - si $ suivi de rien, caractere litteral

- Je sais pas
    - dollar-SQ: $''
    - variable expansions sans {} (e.g. $USER)
    - quotes de quotes

- Pas necessaires (mais pourraient etre sympas):
    - Positional parameters (dont $0)
    - ~

- Pas necessaires:
    - IFS
    - {1..3}, {1,2,3}
