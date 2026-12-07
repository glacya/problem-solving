# BOJ 10809 - 알파벳 찾기
# 난이도: Bronze II
# 푼 날짜: 2020-08-10
# https://www.acmicpc.net/problem/10809

a = input()
for i in range(97,123):
    print(a.find(chr(i)),end=" ")
