# BOJ 2662 - 기업투자
# 난이도: Gold II
# 푼 날짜: 2023-10-21
# https://www.acmicpc.net/problem/2662

n, m = map(int, input().split())
dp = [[0 for i in range(m + 1)] for i in range(n + 1)]
prev = [[0 for i in range(m + 1)] for i in range(n + 1)]
arr = [[0 for i in range(m)] for i in range(n + 1)]

for i in range(1, n + 1):
    a = list(map(int, input().split()))
    arr[i] = a[1:]
    
for i in range(1, m + 1):
    for j in range(n + 1):
        for k in range(n + 1):
            if j + k <= n:
                value = dp[j][i - 1] + arr[k][i - 1]
                if dp[j + k][i] < value:
                    dp[j + k][i] = value
                    prev[j + k][i] = k
                

print(dp[n][m])
st = [0 for i in range(m + 1)]
v = n
for i in range(m, 0, -1):
    st[i] = prev[v][i]
    v -= prev[v][i]
    
for i in range(1, m + 1):
    print(st[i], end=' ')
