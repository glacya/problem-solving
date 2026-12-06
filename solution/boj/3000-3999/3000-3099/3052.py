# BOJ 3052 - 나머지
# 난이도: Bronze II
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/3052

k = set()
for i in range(10):
    k.add(int(input())%42)
print(len(k))
