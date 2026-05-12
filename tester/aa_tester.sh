#!/usr/bin/env bash

export MISH_DIR="$HOME/code/minishell"
export TESTER_DIR="$MISH_DIR/tester"

STOP_ON_FAIL=0
SHOW_ALL=0
VALGRIND=0

VALGRIND_OPTS=(
	--leak-check=full
	--show-leak-kinds=definite,indirect
	--errors-for-leak-kinds=definite,indirect
	--error-exitcode=666
	--track-fds=yes
	--trace-children=no
	--suppressions="$TESTER_DIR/readline.supp"
)

while getopts "asv" opt; do
	case "$opt" in
		s) SHOW_ALL=1 ;;
		a) STOP_ON_FAIL=1 ;;
		v) VALGRIND=1 ;;
		*)
			printf "Usage: %s [-a|--show-all] [-s|--stop-on-fail] [-v|--valgrind] [test_name]\n" "$(basename "$0")" >&2
			exit 1 ;;
	esac
done
shift $((OPTIND - 1))

# Run a specific test if the file name was specified
if [[ $1 ]]; then
	test_lists=("$TESTER_DIR/automated_tests/$1.sh")
else
	test_lists=(
		"$TESTER_DIR/automated_tests/and_or.sh"
		"$TESTER_DIR/automated_tests/builtin_echo.sh"
		"$TESTER_DIR/automated_tests/builtin_exit.sh"
		"$TESTER_DIR/automated_tests/builtin_other.sh"
		"$TESTER_DIR/automated_tests/env.sh"
		"$TESTER_DIR/automated_tests/extra.sh"
		"$TESTER_DIR/automated_tests/heredoc.sh"
		"$TESTER_DIR/automated_tests/pipe.sh"
		"$TESTER_DIR/automated_tests/redir.sh"
		"$TESTER_DIR/automated_tests/syntax.sh"
		"$TESTER_DIR/automated_tests/wildcard.sh"
	)
fi

chmod 000 "$TESTER_DIR/test_files/invalid_permission"

dirs=("outfiles" "outfiles_mish" "outfiles_bash")
for dir in "${dirs[@]}"; do
	if [[ ! -d "$TESTER_DIR/$dir" ]]; then
		mkdir "$TESTER_DIR/$dir"
	fi
done

cleanup() {
	chmod 666 "$TESTER_DIR/test_files/invalid_permission"
}

trap cleanup EXIT

printf "\033[31m"
printf "───────────────────────────────────────────────────────────────────────┐\n"
printf " ███    ███ ██ █████ ██   ██   ██████ █████ █████ ██████ █████ ██████  │\n"
printf " ████  ████ ██ ██    ██   ██     ██   ██    ██      ██   ██    ██   ██ │\n"
printf " ██ ████ ██ ██ █████ ███████     ██   ████  █████   ██   ████  ██████  │\n"
printf " ██  ██  ██ ██    ██ ██   ██     ██   ██       ██   ██   ██    ██   ██ │\n"
printf " ██      ██ ██ █████ ██   ██     ██   █████ █████   ██   █████ ██   ██ │\n"
printf "───────────────────────────────────────────────────────────────────────┘\n"
printf "\033[m"

total_tests=0
total_passed=0

run_test() {
	local tested="$1"

	((++total_tests))

	######################
	##    MISH TESTS    ##
	######################
	rm -rf "$TESTER_DIR/outfiles/"*
	rm -rf "$TESTER_DIR/outfiles_mish/"*
	MISH_ERR=$(mktemp)
	MISH_OUTPUT=$(printf "%s" "$tested" | mish 2>"$MISH_ERR"; ret=$?; printf 'x'; exit $ret)
	MISH_EXIT_CODE=$?
	MISH_OUTPUT="${MISH_OUTPUT%x}"
	MISH_ERROR_MSG=$(sed -E 's/^mi//' < "$MISH_ERR"; printf 'x')
	MISH_ERROR_MSG="${MISH_ERROR_MSG%x}"
	# Mish outfiles
	cp "$TESTER_DIR/outfiles/"* "$TESTER_DIR/outfiles_mish" &>/dev/null

	######################
	##    BASH TESTS    ##
	######################
	rm -rf "$TESTER_DIR/outfiles/"*
	rm -rf "$TESTER_DIR/outfiles_bash/"*
	BASH_ERR=$(mktemp)
	BASH_OUTPUT=$(printf "%s" "$tested" | bash 2>"$BASH_ERR"; ret=$?; printf 'x'; exit $ret)
	BASH_EXIT_CODE=$?
	BASH_OUTPUT="${BASH_OUTPUT%x}"
	BASH_ERROR_MSG=$(sed -E 's/^ba//' < "$BASH_ERR"; printf 'x')
	BASH_ERROR_MSG="${BASH_ERROR_MSG%x}"
	# Bash outfiles
	cp "$TESTER_DIR/outfiles/"* "$TESTER_DIR/outfiles_bash" &>/dev/null

	OUTFILES_DIFF=$(diff --brief "$TESTER_DIR/outfiles_mish" "$TESTER_DIR/outfiles_bash")

	################################
	##    DISPLAY TEST RESULTS    ##
	################################
	[[
		"$MISH_OUTPUT" == "$BASH_OUTPUT" &&
		"$MISH_EXIT_CODE" == "$BASH_EXIT_CODE" &&
		"$MISH_ERROR_MSG" == "$BASH_ERROR_MSG" &&
		-z "$OUTFILES_DIFF"
	]]

	is_test_success=$?

	if [[ $SHOW_ALL -eq 0 && $is_test_success -eq 0 ]]; then
		((++total_passed))
		return
	fi

	printf "\033[1;33mTest %s: \033[m\n" "$total_tests"

	if [[ $is_test_success -eq 0 ]]; then
		printf "\033[1;30;102m OK \033[m\n"
		((++total_passed))
	else
		printf "\033[1;30;101m FAIL \033[m\n"
	fi

	printf "\033[2;3m%s \033[m\n" "$tested"
	printf "\033[1;31mMISH [%s]\n\033[m%s" "$MISH_EXIT_CODE" "$MISH_OUTPUT"
	printf "\033[1;32mBASH [%s]\n\033[m%s\n" "$BASH_EXIT_CODE" "$BASH_OUTPUT"

	if [[ "$OUTFILES_DIFF" ]]; then
		printf "%s\n" "$OUTFILES_DIFF\n"
		printf "\033[31mMISH outfiles:\n"
		cat "$TESTER_DIR/outfiles_mish/*"
		printf "\033[32mBASH outfiles:\n"
		cat "$TESTER_DIR/outfiles_bash/*"
	fi

	if [[ "$MISH_ERROR_MSG" || "$BASH_ERROR_MSG" ]]; then
		printf "\033[1;31mMISH error\033[22;35m\n%s\033[m" "$MISH_ERROR_MSG"
		printf "\033[1;32mBASH error\033[22;35m\n%s\033[m\n" "$BASH_ERROR_MSG"
	fi

	if [[ $is_test_success -eq 1 && $STOP_ON_FAIL -eq 1 ]]; then
		exit 1
	fi

	printf "\033[0;2m───────────────────────────────────────────────────────────────────────────────────\033[m\n"
}

NL=$'\n'

for testfile in "${test_lists[@]}"; do

	section_name="${testfile##*/}"
	section_name="${section_name%.sh}"
	section_name="${section_name//_/ }"
	section_name="${section_name^^}"
	printf "\033[1;30;46m %s \033[m\n\n" "$section_name"

	tested=""
	while IFS= read -r line; do
		if [[ "$line" == "#-"* ]]; then
			run_test "$tested"
			tested=""
		else
			# tested: "line1\nline2\nline3"
			tested="${tested:+$tested$NL}$line"
		fi
	done <"$testfile"
	# Run last test
	run_test "$tested"
done

if [[ "$total_passed" == "$total_tests" ]]; then
	printf "\n\033[1;30;102m SUCCESS \033[49;92m (%s/%s)\n" "$total_passed" "$total_tests"
	exit 0
else
	printf "\n\033[1;30;101m FAILURE \033[49;91m (%s/%s)\n" "$total_passed" "$total_tests"
	exit 1
fi
