# BOJ 2753 - 윤년
# 난이도: Bronze V
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/2753

a = int(input())
k = 0
if a%4 == 0:
    if a%400 != 0 and a%100 == 0:
        pass
    else:
        k=1
print(k)
