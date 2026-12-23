# BOJ 30214 - An Easy-Peasy Problem
# 난이도: Bronze V
# 푼 날짜: 2026-12-17
# https://www.acmicpc.net/problem/30214

s1, s2 = map(int, input().split())

if s1 * 2 >= s2:
    print('E')
else:
    print('H')
