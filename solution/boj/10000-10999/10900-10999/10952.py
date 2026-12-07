# BOJ 10952 - A+B - 5
# 난이도: Bronze V
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/10952

while True:
    a = input()
    if a == "0 0":
        break
    else:
        p,q=map(int,a.split())
        print(p+q)
