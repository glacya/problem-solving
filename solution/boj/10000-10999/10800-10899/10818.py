# BOJ 10818 - 최소, 최대
# 난이도: Bronze III
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/10818

n = input()
l = list(map(int,input().split()))
k = l.copy()
print(min(l), max(k))
