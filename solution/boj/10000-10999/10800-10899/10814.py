# BOJ 10814 - 나이순 정렬
# 난이도: Silver V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10814

k = []
for i in range(int(input())):
    k.append(input())
k = sorted(k, key=lambda alpha: int(alpha.split()[0]))
for l in k:
    print(l)
