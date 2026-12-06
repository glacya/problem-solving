# BOJ 3003 - 킹, 퀸, 룩, 비숍, 나이트, 폰
# 난이도: Bronze V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/3003

import sys
input = sys.stdin.readline

a=list(map(int,input().split()))
print(1-a[0],1-a[1],2-a[2],2-a[3],2-a[4],8-a[5])
