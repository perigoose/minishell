#!/usr/bin/env bash
# Differential tester:
#   1) runs each test in mish and in bash
#   2) compares stdout, stderr, exit code and output files

TESTER_DIR="$(realpath "$(dirname "$0")")"
MISH_DIR="$(dirname "$TESTER_DIR")"
MISH="$MISH_DIR/minishell"
# Exported: the test commands use $TESTER_DIR and $MISH_DIR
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
# Subshell: IFS is changed only to join the patterns with '|'
VG_ERROR_REGEX=$(
    IFS='|'
    echo "${VG_ERROR_PATTERNS[*]}"
)

# Colors (disabled when output is not a terminal or NO_COLOR is set)
if [[ -t 1 && -z "${NO_COLOR:-}" ]]; then
    BOLD=$'\033[1m'
    DIM=$'\033[2m'
    UNDERLINE=$'\033[4m'
    RED=$'\033[31m'
    GREEN=$'\033[32m'
    YELLOW=$'\033[33m'
    CYAN=$'\033[36m'
    RESET=$'\033[m'
else
    BOLD=''
    DIM=''
    UNDERLINE=''
    RED=''
    GREEN=''
    YELLOW=''
    CYAN=''
    RESET=''
fi

usage() {
    cat <<EOF
${BOLD}Mish tester:${RESET} Runs 100s of commands in bash and mish and compares the results

${UNDERLINE}Usage:${RESET}
  $0 [-ahsv] [TEST_SUITE]
  Run one TEST_SUITE or all suites.

${UNDERLINE}Options:${RESET}
  -a  show all tests (default: failures only)
  -h  show this help
  -s  stop on first failure
  -v  run with valgrind (memory and fd leaks, Linux only)

${UNDERLINE}Test suites:${RESET}
EOF
    for f in "$TESTER_DIR"/automated_tests/*.txt; do
        f=${f##*/}
        printf '  %s\n' "${f%.txt}"
    done
}

while getopts ":ahsv" opt; do
    case "$opt" in
    a) SHOW_ALL=1 ;;
    h)
        usage
        exit 0
        ;;
    s) STOP_ON_FAIL=1 ;;
    v) VALGRIND=1 ;;
    *)
        usage >&2
        exit 2
        ;;
    esac
done
shift $((OPTIND - 1))

if [[ ! -x "$MISH" ]]; then
    printf '%s: cannot execute %s, run make first\n' "$0" "$MISH" >&2
    exit 2
fi

if [[ $VALGRIND -eq 1 && "$(uname -s)" == "Darwin" ]]; then
    printf "%s: '-v' option can't be used: valgrind not available on macOS\n" "$0" >&2
    exit 2
fi

if [[ -n "$1" ]]; then
    test_lists=("$TESTER_DIR/automated_tests/$1.txt")
    [[ -f "${test_lists[0]}" ]] || {
        usage >&2
        exit 2
    }
else
    test_lists=("$TESTER_DIR"/automated_tests/*.txt)
fi

MISH_ERR=$(mktemp)
BASH_ERR=$(mktemp)
VG_LOG=$(mktemp)
FAIL_LOG=$(mktemp)

cleanup() {
    chmod 666 "$TESTER_DIR/test_files/invalid_permission"
    rm -f "$MISH_ERR" "$BASH_ERR" "$VG_LOG" "$FAIL_LOG"
    rm -rf "$TESTER_DIR"/{outfiles,outfiles_mish,outfiles_bash}
}
trap cleanup EXIT

chmod 000 "$TESTER_DIR/test_files/invalid_permission"
mkdir -p "$TESTER_DIR"/{outfiles,outfiles_mish,outfiles_bash}

printf '%s' "$BOLD$RED"
cat <<'EOF'
           _     _       _            _
 _ __ ___ (_)___| |__   | |_ ___  ___| |_ ___ _ __
| '_ ` _ \| / __| '_ \  | __/ _ \/ __| __/ _ \ '__|
| | | | | | \__ \ | | | | ||  __/\__ \ ||  __/ |
|_| |_| |_|_|___/_| |_|  \__\___||___/\__\___|_|

EOF
printf '%s' "$RESET"

total_tests=0
total_passed=0

print_details() {
    local label="$1"

    printf '%sTest %s%s %s\n' "$BOLD$YELLOW" "$total_tests" "$RESET" "$label"
    printf '%s%s%s\n\n' "$DIM" "$tested" "$RESET"
    printf '%smish [%s]%s\n%s' "$BOLD$RED" "$MISH_EXIT_CODE" "$RESET" "$MISH_OUTPUT"
    printf '%sbash [%s]%s\n%s\n' "$BOLD$GREEN" "$BASH_EXIT_CODE" "$RESET" "$BASH_OUTPUT"

    if [[ -n "$OUTFILES_DIFF" ]]; then
        printf '%s\n' "$OUTFILES_DIFF"
        printf '%smish outfiles:%s\n' "$RED" "$RESET"
        cat "$TESTER_DIR"/outfiles_mish/* 2>/dev/null
        printf '%sbash outfiles:%s\n' "$GREEN" "$RESET"
        cat "$TESTER_DIR"/outfiles_bash/* 2>/dev/null
    fi

    if [[ -n "$MISH_ERROR_MSG$BASH_ERROR_MSG" ]]; then
        printf '%smish error%s\n%s' "$BOLD$RED" "$RESET" "$MISH_ERROR_MSG"
        printf '%sbash error%s\n%s\n' "$BOLD$GREEN" "$RESET" "$BASH_ERROR_MSG"
    fi

    if [[ $VG_FAILED -eq 1 ]]; then
        printf '\n%sVALGRIND FAIL%s\n' "$BOLD$CYAN" "$RESET"
        cat "$VG_LOG"
    fi

    printf -- '----------------------------------------\n\n'
}

# Runs the current test with the given shell, sets <PREFIX>_OUTPUT,
# <PREFIX>_EXIT_CODE, <PREFIX>_ERROR_MSG and copies its output files.
run_in() {
    local shell="$1" prefix="$2" suffix="$3" err_file="$4" strip="$5"
    local output code errors

    rm -rf "$TESTER_DIR"/outfiles/* "$TESTER_DIR/outfiles_$suffix"/*
    # 'x' sentinel: $( ) strips trailing newlines, which we need to compare
    output=$(
        printf '%s' "$tested" | "$shell" 2>"$err_file"
        ret=$?
        printf x; exit $ret
    )
    code=$?
    errors=$(
        sed -E "s/^$strip//" "$err_file"
        printf x
    )
    cp "$TESTER_DIR"/outfiles/* "$TESTER_DIR/outfiles_$suffix" &>/dev/null

    printf -v "${prefix}_OUTPUT" '%s' "${output%x}"
    printf -v "${prefix}_EXIT_CODE" '%s' "$code"
    printf -v "${prefix}_ERROR_MSG" '%s' "${errors%x}"
}

run_test() {
    tested="$1"
    ((++total_tests))

    # Strip "mi" / "ba": error prefixes "mish:" and "bash:" both become "sh:"
    # The 2nd argument is the variable name prefix: MISH_OUTPUT, BASH_OUTPUT...
    run_in "$MISH" MISH mish "$MISH_ERR" mi
    run_in bash BASH bash "$BASH_ERR" ba
    OUTFILES_DIFF=$(diff --brief "$TESTER_DIR/outfiles_mish" "$TESTER_DIR/outfiles_bash")

    [[ "$MISH_OUTPUT" == "$BASH_OUTPUT" &&
        "$MISH_EXIT_CODE" == "$BASH_EXIT_CODE" &&
        "$MISH_ERROR_MSG" == "$BASH_ERROR_MSG" &&
        -z "$OUTFILES_DIFF" ]]
    local status=$?

    VG_FAILED=0
    if [[ $VALGRIND -eq 1 ]]; then
        printf '%s' "$tested" | valgrind "${VG_OPTS[@]}" --log-file="$VG_LOG" "$MISH" &>/dev/null
        # The log file itself shows up as an open fd: ignore that line
        if grep -E "$VG_ERROR_REGEX" "$VG_LOG" | grep -vqF "${VG_LOG##*/}"; then
            status=1
            VG_FAILED=1
        fi
    fi

    if [[ $status -eq 0 ]]; then
        ((++total_passed))
        if [[ $SHOW_ALL -eq 1 ]]; then
            print_details "${GREEN}OK$RESET"
        else
            printf '%s.%s' "$GREEN" "$RESET"
        fi
        return
    fi

    if [[ $SHOW_ALL -eq 1 ]]; then
        print_details "${RED}FAIL$RESET"
    else
        printf '%sF%s' "$RED" "$RESET"
        print_details "${RED}FAIL$RESET" >>"$FAIL_LOG"
    fi

    if [[ $STOP_ON_FAIL -eq 1 ]]; then
        printf '\n\n'
        cat "$FAIL_LOG"
        exit 1
    fi
}

NL=$'\n'

for testfile in "${test_lists[@]}"; do
    section=${testfile##*/}
    section=${section%.txt}
    # tr instead of ${section^^}: macOS ships bash 3.2
    section=$(tr '_[:lower:]' ' [:upper:]' <<<"$section")
    printf '%s%-16s%s' "$BOLD$CYAN" "$section" "$RESET"

    # Tests are separated by lines starting with "#-"
    tested=""
    while IFS= read -r line; do
        if [[ "$line" == "#-"* ]]; then
            run_test "$tested"
            tested=""
        else
            tested="${tested:+$tested$NL}$line"
        fi
    done <"$testfile"
    # The last test of a file has no "#-" after it
    run_test "$tested"
    printf '\n'
done

if [[ -s "$FAIL_LOG" ]]; then
    printf '\n%s==================== FAILURES ====================%s\n\n' "$BOLD$RED" "$RESET"
    cat "$FAIL_LOG"
fi

if [[ $total_passed -eq $total_tests ]]; then
    printf '\n%sSUCCESS%s (%s/%s)\n\n' "$BOLD$GREEN" "$RESET" "$total_passed" "$total_tests"
    exit 0
fi
printf '\n%sFAILURE%s (%s/%s)\n\n' "$BOLD$RED" "$RESET" "$total_passed" "$total_tests"
exit 1
