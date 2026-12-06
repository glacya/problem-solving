# BOJ 2839 - 설탕 배달
# 난이도: Silver IV
# 푼 날짜: 2020-08-15
# https://www.acmicpc.net/problem/2839

n = int(input())
if n == 4 or n == 7:
    print(-1)
else:
    d = n//5
    n = n%5
    while n%3 != 0:
        n += 5
        d -= 1
    d += n//3
    print(d)
