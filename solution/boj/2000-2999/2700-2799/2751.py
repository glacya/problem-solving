# BOJ 2751 - 수 정렬하기 2
# 난이도: Silver V
# 푼 날짜: 2020-08-13
# https://www.acmicpc.net/problem/2751

import sys
d = []
n = int(sys.stdin.readline())
for i in range(n):
    k = int(input())
    d.append(k)
d.sort()
result = ""
for i in range(n):
    print(d[i])
