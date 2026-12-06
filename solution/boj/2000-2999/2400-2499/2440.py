# BOJ 2440 - 별 찍기 - 3
# 난이도: Bronze IV
# 푼 날짜: 2024-01-18
# https://www.acmicpc.net/problem/2440

n = int(input())

for i in range(n):
    print('*' * (n - i))
