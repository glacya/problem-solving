# BOJ 11650 - 좌표 정렬하기
# 난이도: Silver V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/11650

import sys
input = sys.stdin.readline

l = []
limit = 0
for i in range(int(input().rstrip())):
    l.append(tuple(map(int, input().rstrip().split())))
l = sorted(l, key=lambda alpha:alpha[0])
j = 0
while j < len(l):
    k = 1
    if j == len(l)-1:
        j += 1
        break
    while l[j][0] == l[j+k][0]:
        k += 1
        if j + k == len(l):
            break
    if k != 1:
        l[j:j+k] = sorted(l[j:j+k], key=lambda alpha: alpha[1])
    j += k
    
for m in l:
    print(m[0], m[1])
