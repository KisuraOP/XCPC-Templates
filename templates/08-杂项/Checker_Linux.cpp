#!/bin/bash
set -e
while true; do
	./gen > t.in
	./my < t.in > t.out
	./brute < t.in > t.ans
	if ! diff -wB t.out t.ans; then
		break
	fi
done

# 加权限（一次就行） chmod +x gen my brute run.sh
# 运行 ./run.sh