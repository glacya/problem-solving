# BOJ 10872 - 팩토리얼
# 난이도: Bronze III
# 푼 날짜: 2020-08-08
# https://www.acmicpc.net/problem/10872

a = int(input())

def factorial(n):
    if n==0:
        return 1
    else:
        return n*factorial(n-1)
   
print(factorial(a))
