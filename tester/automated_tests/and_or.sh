# We might need more tests here
###
ls >$TESTER_DIR/outfiles/outfile01 && cat $TESTER_DIR/outfiles/outfile01
###
echo hi || echo bye
###
env | grep USER || grep lucas
###
ls -a && echo pim | echo pam | echo poum && cowsay poum
###
grep -R "TODO" $MISH_DIR/src && echo "Still a lot TODO" || (echo "Finally, nothing TODO" && echo "grep has failed")
