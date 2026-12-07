# BOJ 11399 - ATM
# 난이도: Silver IV
# 푼 날짜: 2020-08-17
# https://www.acmicpc.net/problem/11399

import sys
input = sys.stdin.readline

n = int(input().strip())
p = list(map(int,input().strip().split()))
p.sort()
s = 0
for i in range(n):
    s += (n-i)*p[i]
print(s)
