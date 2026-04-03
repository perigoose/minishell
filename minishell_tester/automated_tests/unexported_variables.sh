# Test:
#   - a=1 b=2 cmd -> in cmd environment, disappear after, but are not expanded (it's done before)!
#   - a=1 b=2 -> In parent environment (but not yet exported)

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
./minishell
echo $a
env | grep a=
###
export a=1
./minishell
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
# TODO: ajouter des tests pour export, qui devrait avoir le meme comportement que env.
export
# OK!
