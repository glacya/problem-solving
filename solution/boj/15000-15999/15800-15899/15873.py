# BOJ 15873 - 공백 없는 A+B
# 난이도: Bronze IV
# 푼 날짜: 2020-08-15
# https://www.acmicpc.net/problem/15873

k = input()
if len(k) == 2:
    print(int(k[0])+int(k[1]))
elif len(k) == 3:
    if k[1] == "0":
        print(int(k[0:2])+int(k[2]))
    else:
        print(int(k[0])+int(k[1:]))
else:
    print(20)
