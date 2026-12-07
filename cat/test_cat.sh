#!/bin/bash

success=0
fail=0
flags=(
    ""
    -n -b -s -e -E -t -T -v
    -nsT -bet -nb -bn -ns -bs -eT -tE
    --number
    --number-nonblank
    --squeeze-blank
    --show-ends
    --show-tabs
    --show-nonprinting
)

test_dir=$(mktemp -d) || exit 1
trap 'rm -rf "$test_dir"' EXIT
printf '\n\n\nHello\n\n\nWorld\n \n\t\nHello\tWorld\n\nLast line' > "$test_dir/test.txt"
printf 'Hello\r\nWorld\r\n' > "$test_dir/test_crlf.txt"
touch "$test_dir/test_empty.txt"
printf 'Hello\rWorld\nA\aB\nC\bD\nOne\tTwo\n\177\n' > "$test_dir/test_v.txt"
python3 -c 'import sys; sys.stdout.buffer.write(bytes(range(256)))' > "$test_dir/test_all_bytes.txt"
printf 'Hello' > "$test_dir/file1.txt"
printf 'World\nTest\n' > "$test_dir/file2.txt"

run_test() {
    cat "$@" > "$test_dir/original.out" 2>/dev/null
    original_status=$?

    ./s21_cat "$@" > "$test_dir/result.out" 2>/dev/null
    result_status=$?
    
    if diff "$test_dir/original.out" "$test_dir/result.out" && [[ $original_status -eq $result_status ]]; then
        echo "PASS: $*"
        ((success++))
    else
        echo "FAIL: $*"
        ((fail++))
    fi
}

for file in test.txt test_crlf.txt test_v.txt test_all_bytes.txt test_empty.txt; do
    for flag in "${flags[@]}"; do
        run_test $flag "$test_dir/$file"
    done
done

for flag in "${flags[@]}"; do
    run_test $flag "$test_dir/file1.txt" "$test_dir/file2.txt"
done

run_test "$test_dir/nonexistent.txt"
run_test "$test_dir/nonexistent.txt" "$test_dir/test.txt"
run_test "$test_dir/test.txt" "$test_dir/nonexistent.txt"
run_test -z "$test_dir/test.txt"
run_test --invalid "$test_dir/test.txt"
run_test -nz "$test_dir/test.txt"
run_test --number -z "$test_dir/test.txt"
run_test "$test_dir"

echo "PASSED: $success"
echo "FAILED: $fail"
echo "TOTAL: $((success + fail))"

if [[ $fail -gt 0 ]]; then
    exit 1
fi

exit 0