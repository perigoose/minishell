# cat << eof << END
# hi
# eof
# hello
# END
###
# cat << eof > out.txt
# saved
# eof
# cat out.txt
# rm out.txt
###
# cat < $MISH_DIR/Makefile << eof < missing | ls
# eof
###
# cat < $MISH_DIR/Makefile << eof < missing << END | echo hi
# eof
# END
###
# echo $MISH_DIR/*
###
# echo $TESTER_DIR/*.supp
###
# ls . /test 2>&1 1>/dev/null
