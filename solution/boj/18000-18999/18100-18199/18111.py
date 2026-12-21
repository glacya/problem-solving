# BOJ 18111 - 마인크래프트
# 난이도: Silver II
# 푼 날짜: 2020-08-16
# https://www.acmicpc.net/problem/18111

n,m,b = map(int,input().split())
hi = 0
d = {}
for _ in range(n):
    k = list(map(int,input().split()))
    for j in k:
        try:
            d[j] += 1
        except:
            d[j] = 1
mintime = 10**10
maxheight = 0
for u in d:
    hi += u*d[u]
for i in range(min(d), min(max(d), (hi+b)//(n*m))+1):
    time = 0
    for j in d:
        if j > i:
            time += (j-i)*2*d[j]
        else:
            time += (i-j)*d[j]
        if time > mintime:
            break
    if mintime >= time:
        mintime = time
        maxheight = i
print(mintime, maxheight)
