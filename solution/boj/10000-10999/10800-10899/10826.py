# BOJ 10826 - 피보나치 수 4
# 난이도: Silver V
# 푼 날짜: 2023-07-17
# https://www.acmicpc.net/problem/10826

n = int(input())

a, b = 0, 1

for i in range(n):
    c = a + b
    a = b
    b = c

print(a)
