# Make more location-insensitive
echo *.md
###
echo d*
###
echo 'd*'
###
echo "d*"
###
d*
###
echo s*
###
echo doesnotexist*
###
doesnotexist*
###
echo 'hello *' d*s d*z world
###
echo 'hello *' mini* bye
###
echo *ME*
###
echo '*'
###
echo "*"
###
*
###
'*'
###
"*"
###
echo * | awk -v RS=" " '{print}' | sort -r
###
< *.md
###
< *.txt
###
cat < README* | head -5
###
> *
###
touch hello.txt
> *.txt
rm hello.txt
###
>> *
###
touch hello.txt
>> *.txt
rm hello.txt
###
< *
###
<< *
###
cat << *
hello
*
