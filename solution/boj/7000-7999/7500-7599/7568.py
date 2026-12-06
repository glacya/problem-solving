# BOJ 7568 - 덩치
# 난이도: Silver V
# 푼 날짜: 2020-08-17
# https://www.acmicpc.net/problem/7568

import sys
input = sys.stdin.readline

d = []
for _ in range(int(input().rstrip())):
    x,y = map(int, input().rstrip().split())
    d.append([x,y])
output = ""
for j in range(len(d)):
    count = 0
    for k in range(len(d)):
        if d[k][0] > d[j][0] and d[k][1] > d[j][1]:
            count += 1
    output += f"{count+1} "
print(output.rstrip())
