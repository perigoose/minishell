# TODO

## README

- [ ] Ajouter info sur les tests (avec un badge ?)
- [ ] Ajouter dependencies (dont libft)

## Code

- [ ] "perror(collect_commands) à changer"

- [ ] il manque le return dans:

```c
if (**line != quote)
    err_syntax_missing_quote(quote, sh);
```

- [ ] Ancien expand_argv avait un check `if (!expanded) return 0;` mais le code en aval (exec_cmd) le traitait comme une erreur fatale via err_perror("expand", sh). Or expand n'est pas un nom de syscall valide pour perror, donc on aurait eu :

```sh
mish: expand: Cannot allocate memory    <-- OK si malloc fail
mish: expand: Success                   <-- si errno = 0 pour une autre raison
```

- [ ] Recheck wildcards (race condition and everything) with the prompt
- [ ] Is it really possible to have a NULL env in `shell_init`?
