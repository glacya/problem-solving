# BOJ 15654 - N과 M (5)
# 난이도: Silver III
# 푼 날짜: 2021-06-22
# https://www.acmicpc.net/problem/15654

from itertools import permutations

N, M = map(int, input().split())
nums = sorted(list(map(int, input().split())))

permu = permutations(nums, M)

for x in permu:
    print(*x, sep=' ', end = '\n')
