# BOJ 24736 - Football Scoring
# 난이도: Bronze V
# 푼 날짜: 2022-04-19
# https://www.acmicpc.net/problem/24736

#6 3 2 1 2

l1 = list(map(int, input().split()))
l2 = list(map(int, input().split()))
coeff = [6, 3, 2, 1, 2]

s1, s2 = 0, 0
for i in range(5):
    s1 += l1[i] * coeff[i]
    s2 += l2[i] * coeff[i]
   
print(s1, s2)
