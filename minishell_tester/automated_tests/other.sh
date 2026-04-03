# My tests

# TODO: unset
# TODO: heredoc

exit >/dev/null
###
exit 2>/dev/null
###
export
###
# os specific
export | sort | grep -v SHLVL | grep -v "declare -x _" | grep -v "PS.="
