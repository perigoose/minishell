#!/usr/bin/env bash

export MISH_DIR="$HOME/code/minishell"
export TESTER_DIR="$MISH_DIR/tester"

KEEP_GOING=0
ONLY_FAILS=0

while [[ $# -gt 0 ]]; do
	case "$1" in
		-k|--keep-going)
			KEEP_GOING=1
			shift
			;;
		-f|--only-fails)
			ONLY_FAILS=1
			shift
			;;
		-kf|-fk)
			KEEP_GOING=1
			ONLY_FAILS=1
			shift
			;;
		-*)
			echo -e "Usage: $(basename "$0") [-k|--keep-going] [-f|--only-fails] [test_name]" >&2
			exit 1
			;;
		*)
			break
			;;
	esac
done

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
		"$TESTER_DIR/automated_tests/zz.sh"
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

	if [[ $ONLY_FAILS -eq 1 && $is_test_success -eq 0 ]]; then
		((++total_passed))
		return
	fi

	echo -ne "\e[1;33mTest $total_tests: \e[m"

	if [[ $is_test_success -eq 0 ]]; then
		echo -e "\e[1;30;102m OK \e[m"
		((++total_passed))
	else
		echo -e "\e[1;30;101m FAIL \e[m"
	fi

	printf "\e[2;3m%s \e[m\n" "$tested"
	printf "\e[1;31mMISH [%s]\n\e[m%s" "$MISH_EXIT_CODE" "$MISH_OUTPUT"
	printf "\e[1;32mBASH [%s]\n\e[m%s\n" "$BASH_EXIT_CODE" "$BASH_OUTPUT"

	if [[ "$OUTFILES_DIFF" ]]; then
		echo -e "$OUTFILES_DIFF"
		echo -e "\e[31mMISH outfiles:"
		cat "$TESTER_DIR/outfiles_mish/*"
		echo -e "\e[32mBASH outfiles:"
		cat "$TESTER_DIR/outfiles_bash/*"
	fi

	if [[ "$MISH_ERROR_MSG" || "$BASH_ERROR_MSG" ]]; then
		printf "\e[1;31mMISH error\e[22;35m\n%s\e[m" "$MISH_ERROR_MSG"
		printf "\e[1;32mBASH error\e[22;35m\n%s\e[m\n" "$BASH_ERROR_MSG"
	fi

	if [[ $is_test_success -eq 1 && $KEEP_GOING -eq 0 ]]; then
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
	echo -e "\n\e[1;30;102m SUCCESS \e[49;92m ($total_passed/$total_tests)\n"
	exit 0
else
	echo -e "\n\e[1;30;101m FAILURE \e[49;91m ($total_passed/$total_tests)\n"
	exit 1
fi
