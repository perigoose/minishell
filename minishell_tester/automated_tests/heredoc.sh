cat << EOF
hello
world
EOF
###
cat << EOF << END
hi
EOF
hello
END
###
cat << EOF | ls
hi
EOF
###
cat << EOF
$USER
hi
EOF
###
cat < minishell.h << EOF < missing | ls
EOF
###
cat < minishell.h << EOF | cat
EOF
###
cat < minishell.h << EOF < missing << END | echo hi
EOF
END
###
cat << $
hi
$
###
<< echo hi
echo
###
# With variables
a="world"
cat << eof
hello $a
eof
###
a="world"
cat << 'eof'
hello $a
$?
eof
###
a="world"
cat << "eof"
hello $a
$?
eof
###
cat << eof
not eof
 eof
eof
###
cat << eof

eof
###
false
cat << eof
$?
eof
###
# TODO: redirection
cat << eof > /tmp/out.txt
saved
eof
cat /tmp/out.txt
rm /tmp/out.txt
###
# TODO: pipe
cat << eof | tr a-z A-Z
hello world
eof
