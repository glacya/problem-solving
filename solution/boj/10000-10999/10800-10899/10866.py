# BOJ 10866 - 덱
# 난이도: Silver IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10866

import sys
input = sys.stdin.readline
q = []
for _ in range(int(input().rstrip())):
    k = input().rstrip()
    if k == "pop_front":
        if len(q) == 0:
            print(-1)
        else:
            print(q.pop(0))
    elif k == "pop_back":
        if len(q) == 0:
            print(-1)
        else:
            print(q.pop())
    elif k == "size":
        print(len(q))
    elif k == "empty":
        if len(q) == 0:
            print(1)
        else:
            print(0)
    elif k == "front":
        if len(q) == 0:
            print(-1)
        else:
            print(q[0])
    elif k == "back":
        if len(q) == 0:
            print(-1)
        else:
            print(q[-1])
    else:
        k = k.split()
        if k[0] == "push_front":
            q.insert(0, k[1])
        else:
            q.append(k[1])
