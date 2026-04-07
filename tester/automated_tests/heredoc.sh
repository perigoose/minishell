cat << eof
hello
world
eof
###
cat << eof | ls
hi
eof
###
cat << eof
$USER
hi
eof
###
cat << $
hi
$
###
<< eof hi
eof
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
cat << eof | tr a-z A-Z
hello world
eof
###
cat << eof
'$HOME'
eof
###
a=1
cat << $a
 $a
$a
###
a=1
cat << '$a'
 $a
$a
###
cat << eo'f'
$USER
'e'of
'eof'
eof
