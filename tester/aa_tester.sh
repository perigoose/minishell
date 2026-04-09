#!/usr/bin/env bash

export MISH_DIR="$HOME/code/minishell"
export TESTER_DIR="$MISH_DIR/tester"
MISH="$MISH_DIR/minishell"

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
		"$TESTER_DIR/automated_tests/wildcard.sh"
		"$TESTER_DIR/automated_tests/zz.sh"
		"$TESTER_DIR/automated_tests/zz_syntax.sh"
	)
fi

chmod 000 "$TESTER_DIR/test_files/invalid_permission"

dirs=("outfiles" "mish_outfiles" "bash_outfiles")
for dir in "${dirs[@]}"; do
	if [[ ! -d "$TESTER_DIR/$dir" ]]; then
		mkdir "$TESTER_DIR/$dir"
	fi
done

cleanup() {
	chmod 666 "$TESTER_DIR/test_files/invalid_permission"
}

trap cleanup EXIT

echo -e "\e[31m"
echo "───────────────────────────────────────────────────────────────────────┐"
echo " ███    ███ ██ █████ ██   ██   ██████ █████ █████ ██████ █████ ██████  │"
echo " ████  ████ ██ ██    ██   ██     ██   ██    ██      ██   ██    ██   ██ │"
echo " ██ ████ ██ ██ █████ ███████     ██   ████  █████   ██   ████  ██████  │"
echo " ██  ██  ██ ██    ██ ██   ██     ██   ██       ██   ██   ██    ██   ██ │"
echo " ██      ██ ██ █████ ██   ██     ██   █████ █████   ██   █████ ██   ██ │"
echo "───────────────────────────────────────────────────────────────────────┘"
echo -e "\e[m"

total_tests=0
total_passed=0

run_test() {
	local tested="$1"

	((++total_tests))

	######################
	##    MISH TESTS    ##
	######################
	rm -rf "$TESTER_DIR/outfiles/"*
	rm -rf "$TESTER_DIR/mish_outfiles/"*
	MISH_OUTPUT=$(printf "%s" "$tested" | $MISH 2>/dev/null)
	MISH_EXIT_CODE=$?
	MISH_ERROR_MSG=$(trap '' PIPE && printf "%s" "$tested" | $MISH 2>&1 >/dev/null | sed -E 's/^mi//')
	# Mish outfiles
	cp "$TESTER_DIR/outfiles/"* "$TESTER_DIR/mish_outfiles" &>/dev/null

	######################
	##    BASH TESTS    ##
	######################
	rm -rf "$TESTER_DIR/outfiles/"*
	rm -rf "$TESTER_DIR/bash_outfiles/"*
	BASH_OUTPUT=$(printf "%s" "$tested" | bash 2>/dev/null)
	BASH_EXIT_CODE=$?
	BASH_ERROR_MSG=$(trap '' PIPE && printf "%s" "$tested" | bash 2>&1 >/dev/null | sed -E 's/^ba//')
	# Bash outfiles
	cp "$TESTER_DIR/outfiles/"* "$TESTER_DIR/bash_outfiles" &>/dev/null

	OUTFILES_DIFF=$(diff --brief "$TESTER_DIR/mish_outfiles" "$TESTER_DIR/bash_outfiles")

	echo -ne "\e[1;33mTest $total_tests: \e[m"

	[[ 
		"$MISH_OUTPUT" == "$BASH_OUTPUT" &&
		"$MISH_EXIT_CODE" == "$BASH_EXIT_CODE" &&
		"$MISH_ERROR_MSG" == "$BASH_ERROR_MSG" &&
		-z "$OUTFILES_DIFF" ]]

	is_test_success=$?

	if [[ $is_test_success -eq 0 ]]; then
		echo -e "\e[1;30;102m OK \e[m"
		((++total_passed))
	else
		echo -e "\e[1;30;101m FAIL \e[m"
	fi

	echo -e "\e[2;3m$tested \e[m\n"
	echo -e "\e[1;31mMISH [$MISH_EXIT_CODE]\n\e[m$MISH_OUTPUT"
	echo -e "\e[1;32mBASH [$BASH_EXIT_CODE]\n\e[m$BASH_OUTPUT\n"

	if [[ "$OUTFILES_DIFF" ]]; then
		echo -e "$OUTFILES_DIFF"
		echo -e "\e[31mMISH outfiles:"
		cat "$TESTER_DIR/mish_outfiles/*"
		echo -e "\e[32mBASH outfiles:"
		cat "$TESTER_DIR/bash_outfiles/*"
	fi

	if [[ "$MISH_ERROR_MSG" || "$BASH_ERROR_MSG" ]]; then
		echo -e "\e[1;31mMISH error\e[22;35m\n$MISH_ERROR_MSG\e[m"
		echo -e "\e[1;32mBASH error\e[22;35m\n$BASH_ERROR_MSG\e[m\n"
	fi

	if [[ $is_test_success -eq 1 ]]; then
		exit 1
	fi

	echo -e "\e[0;2m───────────────────────────────────────────────────────────────────────────────────\e[m"
}

NL=$'\n'

for testfile in "${test_lists[@]}"; do

	section_name="${testfile##*/}"
	section_name="${section_name%.sh}"
	section_name="${section_name//_/ }"
	section_name="${section_name^^}"
	echo -e "\e[1;30;46m $section_name \e[m\n"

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
	echo -e "\n\e[1;30;102m SUCCESS \e[m ($total_passed/$total_tests)\n"
	exit 0
fi
