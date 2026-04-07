# TODO: Recheck
# TODO: unset
export a
echo $a
env | grep a=
###
export a=123
echo $a
env | grep a=
###
echo $a
env | grep a=
###
export a-
###
export a=123 b
echo $a
echo $b
env | grep a=
env | grep b=
###
export a="123 b-"
echo $a
env | grep a=
###
export a-=123
###
export =
###
export 1
###
unset
###
unset HELLO
###
unset HELLO1 HELLO2
###
unset HOME
###
unset PATH
###
unset SHELL
###
unset HELLO=
###
unset A-
###
export HELLO=123 A- WORLD=456
###
unset HELLO A- WORLD
###
export ONE=1 TWO-2 THREE=3 || env | grep THREE
###
a=1
echo $a
###
a=1
env | grep a=
###
a=1
export a
env | grep a=
###
export a=1
export a
env | grep a=
###
export a=1
echo $a
env | grep a=
###
a=1
a=2
echo $a
###
a=1
export a
a=2
env | grep a=
echo 'echo $a' | ./minishell
###
a=
echo $a
###
export a=
env | grep a=
###
export a==
env | grep a=
###
export a====4
env | grep a=
###
a=
export a
env | grep a=
###
export a
env | grep a=
###
a=1
export a
unset a
env | grep a=
###
export a=1 b=2 c=3
env | grep a=
env | grep b=
env | grep c=
###
export a=1 b== c e=
env | grep a=
env | grep b=
env | grep c=
env | grep e=
###
# To test `export`, we need to shave off a few results:
export | sort | grep -v SHLVL | grep -v "-x _" | grep -v "-x LESS_TERMCAP"
