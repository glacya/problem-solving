# BOJ 2675 - 문자열 반복
# 난이도: Bronze II
# 푼 날짜: 2020-08-09
# https://www.acmicpc.net/problem/2675

for i in range(int(input())):
    a, b = input().split()
    for l in b:
        print(l*int(a),end="")
    print()
