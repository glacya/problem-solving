# BOJ 5543 - 상근날드
# 난이도: Bronze IV
# 푼 날짜: 2020-08-17
# https://www.acmicpc.net/problem/5543

k = []
for _ in range(5):
    k.append(int(input()))
print(min(k[0:3])+min(k[3:])-50)
