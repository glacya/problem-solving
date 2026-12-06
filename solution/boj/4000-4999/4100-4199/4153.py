# BOJ 4153 - 직각삼각형
# 난이도: Bronze III
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/4153

while True:
    k = input()
    if k == "0 0 0":
        break
    a,b,c = map(int, k.split())
    if a**2+b**2==c**2 or a**2+c**2==b**2 or b**2+c**2==a**2:
        print("right")
    else:
        print("wrong")
