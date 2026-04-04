echo
###
echo ''
###
echo hello world
###
echo 'hello world'
###
echo "hello world"
###
echo hello'world'
###
echo hello""world
###
echo '$PWD'
###
echo "$PWD"
###
echo "'" '"'
###
echo "> >> < * ? [ ] | ; [ ] || && ( ) & # $ \ <<"
###
echo '> >> < * ? [ ] | ; [ ] || && ( ) & # $ \ <<'
###
echo "Exit code: $?, User: $USER Home: $HOME"
###
echo 'Exit code: $?, User: $USER Home: $HOME'
###
echo $
###
echo $?
###
echo $?HELLO
###
# Quotes inside quotes
echo "'single_inside'"
###
echo "there are 'single quotes inside' double quotes"
###
echo '"double_inside"'
###
echo 'there are "double quotes inside" single quotes'
###
# Empty quotes
echo ""
###
echo ''
###
# Multiple segments
echo "a"'b'c'd'$USER"e"f'g'"$HOME"'$EMPTY'
