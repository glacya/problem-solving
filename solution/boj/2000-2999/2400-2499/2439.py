# BOJ 2439 - 별 찍기 - 2
# 난이도: Bronze IV
# 푼 날짜: 2020-08-09
# https://www.acmicpc.net/problem/2439

n = int(input())
for i in range(n):
    print(" "*(n-i-1)+"*"*(i+1))
