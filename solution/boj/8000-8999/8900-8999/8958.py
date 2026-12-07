# BOJ 8958 - OX퀴즈
# 난이도: Bronze II
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/8958

for i in range(int(input())):
    a = input()
    p, s = 0, 0
    for l in a:
        if l == "O":
            p += 1
            s += p
        else:
            p = 0
    print(s)
