# BOJ 15552 - 빠른 A+B
# 난이도: Bronze IV
# 푼 날짜: 2020-08-09
# https://www.acmicpc.net/problem/15552

import sys
input = sys.stdin.readline
T = int(input())
for i in range(T) :
    a, b = input().split()
    print(int(a) + int(b))
