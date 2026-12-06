# BOJ 2475 - 검증수
# 난이도: Bronze V
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/2475

a = map(int, input().split())
k = 0
for i in a:
    k += i**2
print(k%10)
