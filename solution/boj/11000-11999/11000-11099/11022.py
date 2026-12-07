# BOJ 11022 - A+B - 8
# 난이도: Bronze V
# 푼 날짜: 2020-08-15
# https://www.acmicpc.net/problem/11022

for i in range(int(input())):
    a,b = map(int,input().split())
    print(f"Case #{i+1}: {a} + {b} = {a+b}")
