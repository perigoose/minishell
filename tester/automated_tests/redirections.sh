# Can probably be simplified?
grep hi <$TESTER_DIR/test_files/infile
###
grep hi "<inside_quotes" <$TESTER_DIR/test_files/infile
###
grep hi <$TESTER_DIR/test_files/infile
###
echo hi bye bye <$TESTER_DIR/test_files/infile
###
grep music <$TESTER_DIR/test_files/infile_big <$TESTER_DIR/test_files/infile
###
echo <"$TESTER_DIR/test_files/infile" "hello   world"
###
cat <"$TESTER_DIR/test_files/file name with spaces"
###
cat <$TESTER_DIR/test_files/infile_big $TESTER_DIR/test_files/infile
###
cat <"1""2"
###
cat <"1" "2"
###
echo <"$TESTER_DIR/test_files/infile" <missing <"$TESTER_DIR/test_files/infile"
###
echo <missing <"$TESTER_DIR/test_files/infile" <missing
###
cat <"$TESTER_DIR/test_files/infile"
###
echo <"$TESTER_DIR/test_files/infile_big" | cat <"$TESTER_DIR/test_files/infile"
###
echo <"$TESTER_DIR/test_files/infile_big" | cat "$TESTER_DIR/test_files/infile"
###
echo <"$TESTER_DIR/test_files/infile_big" | echo <"$TESTER_DIR/test_files/infile"
###
echo hi | cat <"$TESTER_DIR/test_files/infile"
###
echo hi | cat "$TESTER_DIR/test_files/infile"
###
cat <"$TESTER_DIR/test_files/infile" | echo hi
###
cat <"$TESTER_DIR/test_files/infile" | grep hello
###
cat <"$TESTER_DIR/test_files/infile_big" | echo hi
###
cat <missing
###
cat <missing | cat
###
cat <missing | echo hi
###
cat <missing | cat <"$TESTER_DIR/test_files/infile"
###
echo <123 <456 hi | echo 42
###
ls >$TESTER_DIR/outfiles/outfile01
###
ls >$TESTER_DIR/outfiles/outfile01
###
echo hi bye >$TESTER_DIR/outfiles/outfile01
###
# rm $TESTER_DIR/outfiles/*
rm $TESTER_DIR/outfiles/outfile01 $TESTER_DIR/outfiles/outfile02
ls >$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/outfiles/outfile02
ls $TESTER_DIR/outfiles
###
ls >$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/test_files/invalid_permission
###
ls >"$TESTER_DIR/outfiles/outfile with spaces"
###
ls >"$TESTER_DIR/outfiles/outfile""1""2"
###
ls >"$TESTER_DIR/outfiles/outfile01" >$TESTER_DIR/test_files/invalid_permission >"$TESTER_DIR/outfiles/outfile02"
###
ls >$TESTER_DIR/test_files/invalid_permission >"$TESTER_DIR/outfiles/outfile01" >$TESTER_DIR/test_files/invalid_permission
###
cat <"$TESTER_DIR/test_files/infile" >"$TESTER_DIR/outfiles/outfile01"
###
echo hi >$TESTER_DIR/outfiles/outfile01 | echo bye
###
echo hi >$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/outfiles/outfile02 | echo bye
###
echo hi | echo >$TESTER_DIR/outfiles/outfile01 bye
###
echo hi | echo bye >$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/outfiles/outfile02
###
echo hi >$TESTER_DIR/outfiles/outfile01 | echo bye >$TESTER_DIR/outfiles/outfile02
###
echo hi >$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/test_files/invalid_permission | echo bye
###
echo hi >$TESTER_DIR/test_files/invalid_permission | echo bye
###
echo hi >$TESTER_DIR/test_files/invalid_permission >$TESTER_DIR/outfiles/outfile01 | echo bye
###
echo hi | echo bye >$TESTER_DIR/test_files/invalid_permission
###
echo hi | >$TESTER_DIR/outfiles/outfile01 echo bye >$TESTER_DIR/test_files/invalid_permission
###
echo hi | echo bye >$TESTER_DIR/test_files/invalid_permission >$TESTER_DIR/outfiles/outfile01
###
cat <"$TESTER_DIR/test_files/infile" >$TESTER_DIR/test_files/invalid_permission
###
cat >$TESTER_DIR/test_files/invalid_permission <"$TESTER_DIR/test_files/infile"
###
cat <missing >$TESTER_DIR/outfiles/outfile01
###
cat >$TESTER_DIR/outfiles/outfile01 <missing
###
cat <missing >$TESTER_DIR/test_files/invalid_permission
###
cat >$TESTER_DIR/test_files/invalid_permission <missing
###
cat >$TESTER_DIR/outfiles/outfile01 <missing >$TESTER_DIR/test_files/invalid_permission
###
ls >>$TESTER_DIR/outfiles/outfile01
###
ls >>$TESTER_DIR/outfiles/outfile01
###
ls >>$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/outfiles/outfile01
###
ls >$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/outfiles/outfile01
###
ls >$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/outfiles/outfile01 >$TESTER_DIR/outfiles/outfile02
###
ls >>$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/outfiles/outfile02
###
ls >>$TESTER_DIR/test_files/invalid_permission
###
ls >>$TESTER_DIR/test_files/invalid_permission >>$TESTER_DIR/outfiles/outfile01
###
ls >>$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/test_files/invalid_permission
###
ls >$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/test_files/invalid_permission >>$TESTER_DIR/outfiles/outfile02
###
ls <missing >>$TESTER_DIR/test_files/invalid_permission >>$TESTER_DIR/outfiles/outfile02
###
ls >>$TESTER_DIR/test_files/invalid_permission >>$TESTER_DIR/outfiles/outfile02 <missing
###
echo hi >>$TESTER_DIR/outfiles/outfile01 | echo bye
###
echo hello world >>$TESTER_DIR/outfiles/outfile01
###
echo hello world >>$TESTER_DIR/outfiles/outfile01 | echo bye
###
echo hi >>$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/outfiles/outfile02 | echo bye
###
echo hi | echo >>$TESTER_DIR/outfiles/outfile01 bye
###
echo hi | echo bye >>$TESTER_DIR/outfiles/outfile01 >>$TESTER_DIR/outfiles/outfile02
###
echo hi >>$TESTER_DIR/outfiles/outfile01 | echo bye >>$TESTER_DIR/outfiles/outfile02
###
echo hi >>$TESTER_DIR/test_files/invalid_permission | echo bye
###
echo hi >>$TESTER_DIR/test_files/invalid_permission >$TESTER_DIR/outfiles/outfile01 | echo bye
###
echo hi | echo bye >>$TESTER_DIR/test_files/invalid_permission
###
echo hi | echo >>$TESTER_DIR/outfiles/outfile01 bye >$TESTER_DIR/test_files/invalid_permission
###
cat <$MISH_DIR/include/minishell.h >$TESTER_DIR/outfiles/outfile
###
cat <$MISH_DIR/include/minishell.h | ls
###
>hello
ls hello
rm hello
