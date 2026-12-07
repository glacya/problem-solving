# BOJ 11050 - 이항 계수 1
# 난이도: Bronze I
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/11050

import sys
input = sys.stdin.readline

def fac(x):
    if x == 0:
        return 1
    else:
        return x * fac(x-1)

a, b = map(int, input().rstrip().split())
print(fac(a)//fac(b)//fac(a-b))
