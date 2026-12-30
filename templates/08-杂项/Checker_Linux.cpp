#!/bin/bash
set -e
while true; do
	./gen > a.in
	./my < a.in > a.out
	./brute < a.in > a.ans
	if ! diff -wB a.out a.ans; then
		break
	fi
done

# 加权限（一次就行） chmod +x gen my brute run.sh
# 运行 ./run.sh