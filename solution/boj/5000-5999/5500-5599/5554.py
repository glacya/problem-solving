# BOJ 5554 - 심부름 가는 길
# 난이도: Bronze IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/5554

k = 0
for _ in range(4):
    k += int(input())
print(k//60)
print(k%60)
