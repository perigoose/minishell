#!/usr/bin/env bash

TESTER_DIR="$(realpath "$(dirname "$0")")"
MISH_DIR="$(dirname "$TESTER_DIR")"
MISH="$MISH_DIR/minishell"
export TESTER_DIR MISH_DIR

STOP_ON_FAIL=0
SHOW_ALL=0
VALGRIND=0

VG_OPTS=(
    --leak-check=full
    --show-leak-kinds=all
    --track-fds=yes
    --trace-children=no
)
VG_ERROR_PATTERNS=(
    "(definitely|indirectly|possibly) lost: [1-9]"
    "(still reachable|suppressed): [1-9]"
    "Open file descriptor ([0-9]|[0-9]{2,}):"
    "Invalid (read|write|free)"
    "uninitialised"
    "Mismatched"
    "overlap"
)
VG_ERROR_REGEX=$(
    IFS='|'
    echo "${VG_ERROR_PATTERNS[*]}"
)

while getopts ":asv" opt; do
    case "$opt" in
    a) SHOW_ALL=1 ;;
    s) STOP_ON_FAIL=1 ;;
    v) VALGRIND=1 ;;
    *)
        printf "Usage: %s [-asv] [test_name]\n" "$(basename "$0")" >&2; exit 2
        ;;
    esac
done
shift $((OPTIND - 1))

if [[ $VALGRIND -eq 1 && "$(uname -s)" == "Darwin" ]]; then
    printf "%s: '-v' option can't be used: valgrind not available on macOS\n" "$(basename "$0")"
    exit 2
fi

if [[ $1 ]]; then
    test_lists=("$TESTER_DIR/automated_tests/$1.sh")
else
    test_lists=(
        "$TESTER_DIR/automated_tests/and_or.sh"
        "$TESTER_DIR/automated_tests/builtin_cd_pwd.sh"
        "$TESTER_DIR/automated_tests/builtin_echo.sh"
        "$TESTER_DIR/automated_tests/builtin_exit.sh"
        "$TESTER_DIR/automated_tests/heredoc.sh"
        "$TESTER_DIR/automated_tests/pipe.sh"
        "$TESTER_DIR/automated_tests/redir.sh"
        "$TESTER_DIR/automated_tests/syntax.sh"
        "$TESTER_DIR/automated_tests/variable.sh"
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

MISH_ERR=$(mktemp)
BASH_ERR=$(mktemp)

cleanup() {
    chmod 666 "$TESTER_DIR/test_files/invalid_permission"
    rm -f "$MISH_ERR" "$BASH_ERR"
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

    ##################
    #   MISH TESTS   #
    ##################
    rm -rf "$TESTER_DIR/outfiles/"*
    rm -rf "$TESTER_DIR/outfiles_mish/"*
    MISH_OUTPUT=$(
        printf "%s" "$tested" | "$MISH" 2>"$MISH_ERR"
        ret=$?
        # $( ) strips trailing newlines so 'end' is used as sentinel
        printf 'end'
        exit $ret
    )
    MISH_EXIT_CODE=$?
    MISH_OUTPUT="${MISH_OUTPUT%end}"
    MISH_ERROR_MSG=$(
        sed -E 's/^mi//' <"$MISH_ERR"
        printf 'end'
    )
    MISH_ERROR_MSG="${MISH_ERROR_MSG%end}"
    # Mish outfiles
    cp "$TESTER_DIR/outfiles/"* "$TESTER_DIR/outfiles_mish" &>/dev/null

    ##################
    #   BASH TESTS   #
    ##################
    rm -rf "$TESTER_DIR/outfiles/"*
    rm -rf "$TESTER_DIR/outfiles_bash/"*
    BASH_OUTPUT=$(
        printf "%s" "$tested" | bash 2>"$BASH_ERR"
        ret=$?
        printf 'end'; exit $ret
    )
    BASH_EXIT_CODE=$?
    BASH_OUTPUT="${BASH_OUTPUT%end}"
    BASH_ERROR_MSG=$(
        sed -E 's/^ba//' <"$BASH_ERR"
        printf 'end'
    )
    BASH_ERROR_MSG="${BASH_ERROR_MSG%end}"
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
        -z "$OUTFILES_DIFF" ]]

    test_exit_status=$?

    VG_FAILED=0
    VG_LOG=""
    if [[ $VALGRIND -eq 1 ]]; then
        VG_LOG=$(mktemp)
        printf "%s" "$tested" | valgrind "${VG_OPTS[@]}" --log-file="$VG_LOG" "$MISH" &>/dev/null
        if grep -E "$VG_ERROR_REGEX" "$VG_LOG" | grep -vqF "$VG_LOG"; then
            test_exit_status=1
            VG_FAILED=1
        fi
    fi

    if [[ $SHOW_ALL -eq 0 && $test_exit_status -eq 0 ]]; then
        ((++total_passed))
        [[ -n "$VG_LOG" ]] && rm -f "$VG_LOG"
        return
    fi

    printf "\033[1;33mTest %s \033[m" "$total_tests"

    if [[ $test_exit_status -eq 0 ]]; then
        printf "\033[1;30;102m OK \033[m\n"
        ((++total_passed))
    else
        printf "\033[1;30;101m FAIL \033[m\n"
    fi

    printf "\033[2;3m%s \033[m\n\n" "$tested"
    printf "\033[1;31mMISH [%s]\n\033[m%s" "$MISH_EXIT_CODE" "$MISH_OUTPUT"
    printf "\033[1;32mBASH [%s]\n\033[m%s\n" "$BASH_EXIT_CODE" "$BASH_OUTPUT"

    if [[ "$OUTFILES_DIFF" ]]; then
        printf "%s\n" "$OUTFILES_DIFF\n"
        printf "\033[31mMISH outfiles:\n"
        cat "$TESTER_DIR/outfiles_mish/"*
        printf "\033[32mBASH outfiles:\n"
        cat "$TESTER_DIR/outfiles_bash/"*
    fi

    if [[ "$MISH_ERROR_MSG" || "$BASH_ERROR_MSG" ]]; then
        printf "\033[1;31mMISH error\033[22;95m\n%s\033[m" "$MISH_ERROR_MSG"
        printf "\033[1;32mBASH error\033[22;95m\n%s\033[m\n" "$BASH_ERROR_MSG"
    fi

    if [[ $VG_FAILED -eq 1 ]]; then
        printf "\n\033[1;30;44m VALGRIND FAIL \033[22;34;49m\n"
        cat "$VG_LOG"
        printf "\033[m\n"
    fi
    [[ -n "$VG_LOG" ]] && rm -f "$VG_LOG"

    if [[ $test_exit_status -eq 1 && $STOP_ON_FAIL -eq 1 ]]; then
        exit 1
    fi

    printf "\033[m───────────────────────────────────────────────────────────────────────────────────\033[m\n\n"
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
