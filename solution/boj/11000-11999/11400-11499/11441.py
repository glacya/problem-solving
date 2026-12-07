# BOJ 11441 - 합 구하기
# 난이도: Silver III
# 푼 날짜: 2022-06-27
# https://www.acmicpc.net/problem/11441

import sys
input = sys.stdin.readline

N = int(input())
haps = [0] * (N + 1)
nums = input().split()

for (i, num) in enumerate(nums):
    haps[i + 1] = haps[i] + int(num)

M = int(input())

for i in range(M):
    a, b = map(int, input().split())
    print(haps[b] - haps[a - 1])
