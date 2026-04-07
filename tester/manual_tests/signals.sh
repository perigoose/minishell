<CTRL+C>
###
<CTRL+D>
###
<CTRL+\>
###
<CTRL+C>
<CTRL+C>
exit
###
<CTRL+C>
<CTRL+C>
<CTRL+D>

###
cat | ls
<ENTER>
###
cat | ls
<CTRL+C>
###
cat | ls
<CTRL+D>
###
cat | ls
<CTRL+\>

###
grep hi | ls
<ENTER>
<CTRL+D>
###
grep hi | ls
<CTRL+D>
###
grep hi | ls
hi
<ENTER>
<CTRL+D>
###
grep hi | ls
<CTRL+\>
###
grep hi | ls
<CTRL+C>
###
grep hi | ls
hi
<ENTER>
<CTRL+\>

###
./test_files/loop.out
<CTRL+C>
###
./test_files/loop.out
<CTRL+D> # does nothing
###
./test_files/loop.out
<CTRL+\> -> workspaces: ^\Quit\n

###
./test_files/loop.out | ls
<CTRL+C>
###
./test_files/loop.out | ls
<CTRL+D>
###
./test_files/loop.out | ls
<CTRL+\>

###
ls | ./test_files/loop.out
<CTRL+C>
###
ls | ./test_files/loop.out
<CTRL+D>
###
ls | ./test_files/loop.out
<CTRL+\>

###
hello
<CTRL+C> # Check that the new line is empty

###
cat << eof
<CTRL+C>

###
# TODO: SIGINT (FAILURE (main))
cat << eof
hello
<CTRL+C>
echo $?
