# BOJ 9012 - 괄호
# 난이도: Silver IV
# 푼 날짜: 2020-08-13
# https://www.acmicpc.net/problem/9012

a=int(input())
for i in range(a):
    d={"(":0, ")":0}
    go = True
    for j in input():
        d[j] += 1
        if d[")"] > d["("]:
            go = False
            break
    if go:
        if d[")"] == d["("]:
            print("YES")
            continue
    print("NO")
