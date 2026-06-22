# Main

"perror(collect_commands) a changer"

---

il manque le return dans:
if (**line != quote)
    err_syntax_missing_quote(quote, sh);

---

Ancien expand_argv avait un check if (!expanded) return 0;
mais le code en aval (exec_cmd) le traitait comme une erreur fatale via err_perror("expand", sh).
Or expand n'est pas un nom de syscall valide pour perror, donc on aurait eu :
mish: expand: Cannot allocate memory    <-- OK si malloc fail
mish: expand: Success                   <-- si errno = 0 pour une autre raison

---

Recheck wildcards (race condition and everything) with the prompt
