# tests/test_split.sh
#!/bin/bash
cd ~/minishell
check() {
    got=$(printf '%s\n' "$1" | ./todo1 | grep 'argc = ')
    [ "$got" = "argc = $2" ] && echo "PASS: '$1'" || echo "FAIL: '$1' got [$got] want argc=$2"
}
check 'ls -l /tmp' 3
check 'ls    -l' 2
check '' 0
check '   ' 0
check 'ls -l ' 2