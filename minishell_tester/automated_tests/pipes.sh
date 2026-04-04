env | sort | grep -v SHLVL | grep -v '^_'
###
cat $TESTER_DIR/test_files/infile_big | grep music
###
cat $MISH_DIR/include/minishell.h | grep '^t_node.*);$'
###
export NOT_EXPORTED=123 | env | grep NOT_EXPORTED
