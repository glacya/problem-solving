# BOJ 3644 - 그래프 매칭
# 난이도: Gold III
# 푼 날짜: 2024-01-17
# https://www.acmicpc.net/problem/3644

dp = [[0, 0] for i in range(10001)]
dp[1] = 1
dp[2] = 2

for i in range(3, 10001):
    dp[i] = dp[i - 1] + dp[i - 2]

import sys

for line in sys.stdin:
    n = int(line)
    
    print(dp[n] + dp[n - 2])
