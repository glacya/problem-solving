# BOJ 2908 - 상수
# 난이도: Bronze II
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/2908

a,b = input().split()
print(max((a[::-1],b[::-1])))
