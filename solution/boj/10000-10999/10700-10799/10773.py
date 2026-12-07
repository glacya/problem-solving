# BOJ 10773 - 제로
# 난이도: Silver IV
# 푼 날짜: 2020-08-16
# https://www.acmicpc.net/problem/10773

import array
import sys
input = sys.stdin.readline

a = array.array('i')
s = 0
for _ in range(int(input().rstrip())):
    k = int(input().rstrip())
    if k == 0:
        s -= a.pop()
    else:
        a.append(k)
        s += k
print(s)
