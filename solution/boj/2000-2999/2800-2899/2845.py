# BOJ 2845 - 파티가 끝나고 난 뒤
# 난이도: Bronze IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/2845

import sys
input = sys.stdin.readline

a,b=map(int,input().split())
c=list(map(int,input().split()))
for num in c:
    print(num-a*b, end=" ")
