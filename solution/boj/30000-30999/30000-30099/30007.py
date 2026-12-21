# BOJ 30007 - 라면 공식
# 난이도: Bronze V
# 푼 날짜: 2023-12-20
# https://www.acmicpc.net/problem/30007

n = int(input())

for i in range(n):
    a, b, x = map(int, input().split())
    print(a * (x - 1) + b)
