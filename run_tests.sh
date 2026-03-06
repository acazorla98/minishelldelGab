#!/bin/bash

cd /home/fragamez/Desktop/minishell

echo "=== Test 1: Basic echo ==="
echo -e "echo hello\nexit" | ./minishell

echo -e "\n=== Test 2: Redirection to file ==="
rm -f /tmp/test_output.txt
echo -e "echo test > /tmp/test_output.txt\nexit" | ./minishell
if [ -f /tmp/test_output.txt ]; then
    echo "File created: $(cat /tmp/test_output.txt)"
else
    echo "ERROR: File not created"
fi

echo -e "\n=== Test 3: Append redirection ==="
echo -e "echo line2 >> /tmp/test_output.txt\nexit" | ./minishell
echo "File contents:"
cat /tmp/test_output.txt

echo -e "\n=== Test 4: Pipe simple ==="
echo -e "echo hello | wc -c\nexit" | timeout 2 ./minishell

echo -e "\n=== Test 5: Complex pipe ==="
echo -e "ls /tmp | grep test | wc -l\nexit" | timeout 2 ./minishell

echo -e "\n=== Test 6: cd command ==="
echo -e "pwd\ncd /tmp\npwd\nexit" | ./minishell

echo -e "\n=== Test 7: export and env ==="
echo -e "export TEST_VAR=hello\nenv | grep TEST_VAR\nexit" | ./minishell
