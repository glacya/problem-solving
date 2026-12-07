# BOJ 10430 - 나머지
# 난이도: Bronze V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10430

a,b,c = map(int,input().split())
print((a+b)%c)
print((a%c+b%c)%c)
print((a*b)%c)
print((a%c*b%c)%c)
