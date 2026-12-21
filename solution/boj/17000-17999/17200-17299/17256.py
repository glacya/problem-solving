# BOJ 17256 - 달달함이 넘쳐흘러
# 난이도: Bronze IV
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/17256

a = list(map(int,input().split()))
c = list(map(int,input().split()))
b = []
b.append(c[0]-a[2])
b.append(c[1]//a[1])
b.append(c[2]-a[0])
print(b[0],b[1],b[2])
