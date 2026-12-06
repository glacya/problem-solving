# BOJ 2553 - 마지막 팩토리얼 수
# 난이도: Silver II
# 푼 날짜: 2022-04-27
# https://www.acmicpc.net/problem/2553

factorial = 1

N = int(input())
for i in range(1, N+1):
    factorial = i * factorial
    factorial %= 10000000
    while factorial % 10 == 0:
        factorial //= 10
    i += 1

print(factorial % 10)
