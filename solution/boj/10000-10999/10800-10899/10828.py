# BOJ 10828 - 스택
# 난이도: Silver IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10828

import sys
input = sys.stdin.readline

stack = []
for i in range(int(input().rstrip())):
    k = input().rstrip()
    if k == "top":
        if len(stack) > 0:
            print(stack[-1])
        else:
            print(-1)
    elif k == "size":
        print(len(stack))
    elif k == "empty":
        if len(stack) == 0:
            print(1)
        else:
            print(0)
    elif k == "pop":
        if len(stack) > 0:
            print(stack.pop())
        else:
            print(-1)
    else:
        num = k.split()[1]
        stack.append(num)
