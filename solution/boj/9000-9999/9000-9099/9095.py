# BOJ 9095 - 1, 2, 3 더하기
# 난이도: Silver III
# 푼 날짜: 2020-08-17
# https://www.acmicpc.net/problem/9095

import sys
input = sys.stdin.readline

case = [1, 2, 4]
for i in range(7):
    case.append(case[i]+case[i+1]+case[i+2])
for _ in range(int(input())):
    print(case[int(input().strip())-1])
