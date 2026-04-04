# TODO: unset
# TODO: ajouter des tests pour export, qui devrait avoir le meme comportement que env.
# export
# TODO:
#   - a=1 b=2 cmd -> in cmd environment, disappear after, but are not expanded (it's done before)!
#   - a=1 b=2 -> In parent environment (but not yet exported)
exit >/dev/null
###
exit 2>/dev/null
###
export
###
# os specific
export | sort | grep -v SHLVL | grep -v "declare -x _" | grep -v "PS.="
###
# cat << eof << END
# hi
# eof
# hello
# END
###
# cat << eof > /tmp/out.txt
# saved
# eof
# cat /tmp/out.txt
# rm /tmp/out.txt
###
# cat < $MISH_DIR/Makefile << eof < missing | ls
# eof
###
# cat < $MISH_DIR/Makefile << eof | cat
# eof
###
# cat < $MISH_DIR/Makefile << eof < missing << END | echo hi
# eof
# END
