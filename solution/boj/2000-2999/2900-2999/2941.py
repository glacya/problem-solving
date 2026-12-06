# BOJ 2941 - 크로아티아 알파벳
# 난이도: Silver V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/2941

import sys
input = sys.stdin.readline

t = input()
n = 0
k = 0
while n < len(t)-1:
    if t[n] not in ["n","c","d","l","s","z"]:
        pass
    elif t[n] == "c":
        if t[n+1] in ["=","-"]:
            n += 1
    elif t[n] in ["s", "z"]:
        if t[n+1] == "=":
            n += 1
    elif t[n] in ["l", "n"]:
        if t[n+1] == "j":
            n += 1
    elif t[n] == "d":
        if t[n+1] == "-":
            n += 1
        elif t[n+1] == "z":
            try:
                if t[n+2] == "=":
                    n += 2
            except:
                pass
    n += 1
    k += 1
print(k)
