# BOJ 10816 - 숫자 카드 2
# 난이도: Silver IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10816

d = {}
n = input()
a = input().split()
m = input()
b = input().split()

for i in a:
    try:
        d[i] += 1
    except:
        d[i] = 1
for j in b:
    try:
        print(d[j], end=' ')
    except:
        print(0, end=' ')
