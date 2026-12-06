# BOJ 2562 - 최댓값
# 난이도: Bronze III
# 푼 날짜: 2020-08-09
# https://www.acmicpc.net/problem/2562

a = []
for i in range(9):
    a.append(int(input()))

print(max(a))
print(a.index(max(a))+1)
