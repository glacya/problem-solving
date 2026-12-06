# BOJ 2798 - 블랙잭
# 난이도: Bronze II
# 푼 날짜: 2020-08-13
# https://www.acmicpc.net/problem/2798

import sys
input = sys.stdin.readline
a, b = map(int,input().split())
c = list(map(int, input().split()))

m = 0
for i in range(a-2):
    for j in range(i+1, a-1):
        for k in range(j+1, a):
            if c[i]+c[j]+c[k] > b:
                continue
            m = max(m, c[i]+c[j]+c[k])
print(m)
