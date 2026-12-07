# BOJ 10250 - ACM 호텔
# 난이도: Bronze III
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10250

for _ in range(int(input())):
    a,q,b=map(int,input().split())
    k = b%a
    if k==0:
        k = a
    print(str(k)+'{0:0>2}'.format((b-1)//a+1))
