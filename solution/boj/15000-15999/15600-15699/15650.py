# BOJ 15650 - N과 M (2)
# 난이도: Silver III
# 푼 날짜: 2021-06-22
# https://www.acmicpc.net/problem/15650

from itertools import combinations

N, M = map(int, input().split())
combi = combinations(list(range(1, N + 1)), M)

for x in combi:
    print(*x, sep=' ', end = '\n')
