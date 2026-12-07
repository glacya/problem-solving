# BOJ 10810 - 공 넣기
# 난이도: Bronze III
# 푼 날짜: 2024-01-07
# https://www.acmicpc.net/problem/10810

n, m = map(int, input().split())

l = [0 for i in range(n)]

for i in range(m):
    a, b, c = map(int, input().split())
    for j in range(a - 1, b):
        l[j] = c

for i in range(n):
    print(l[i], end=' ')
