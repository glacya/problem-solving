# BOJ 27294 - 몇개고?
# 난이도: Bronze V
# 푼 날짜: 2023-12-28
# https://www.acmicpc.net/problem/27294

a, b = map(int, input().split())

if (a >= 12 and a <= 16) and b == 0:
    print(320)
else:
    print(280)
