# BOJ 2805 - 나무 자르기
# 난이도: Silver II
# 푼 날짜: 2020-08-16
# https://www.acmicpc.net/problem/2805

import sys
input = sys.stdin.readline

def cal(data, height):
    s = 0
    for d in data:
        if d > height:
            s += d - height
    return s

n, m = map(int,input().rstrip().split())
l = list(map(int,input().rstrip().split()))
low = 0
hi = max(l)
mid = (hi-low)//2+low
while low < mid < hi:
    if cal(l, mid) < m:
        hi = mid
    elif cal(l, mid) > m:
        low = mid
    else:
        break
    mid = (hi-low)//2+low
print(mid)
