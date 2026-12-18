# BOJ 15829 - Hashing
# 난이도: Bronze II
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/15829

n = int(input())
s = input()
d = ""
for l in s:
    if l >= "j":
        d = chr(ord(l)-9) + d
    else:
        d = chr(ord(l)-48) + d
print(int(d, 31)%1234567891)
