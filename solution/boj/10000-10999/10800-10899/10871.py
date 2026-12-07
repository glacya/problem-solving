# BOJ 10871 - X보다 작은 수
# 난이도: Bronze V
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/10871

a, b = input().split()
c = input().split()
for l in c:
    if int(l) < int(b):
        print(l, end=" ")
