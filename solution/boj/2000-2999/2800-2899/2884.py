# BOJ 2884 - 시계
# 난이도: Bronze III
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/2884

a,b = map(int,input().split())
b -= 45
if b < 0:
    a -= 1
    b += 60
    if a < 0:
        a = 23
print(a,b)
