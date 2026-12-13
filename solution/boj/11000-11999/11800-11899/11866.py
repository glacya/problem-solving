# BOJ 11866 - 요세푸스 문제 0
# 난이도: Silver IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/11866

import sys
input = sys.stdin.readline

n, k = map(int,input().rstrip().split())
l = []
y = []
for i in range(n):
    l.append(i+1)
tr = k-1
while len(y) < n:
    y.append(l.pop(tr))
    if len(l) == 0:
        break
    tr += k-1
    if tr >= len(l):
        tr = tr%len(l)
print("<",end="")
for i in range(len(y)):
    print(y[i],end="")
    if i != len(y)-1:
        print(", ",end="")
print(">",end="")
