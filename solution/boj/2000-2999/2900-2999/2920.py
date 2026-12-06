# BOJ 2920 - 음계
# 난이도: Bronze II
# 푼 날짜: 2020-08-09
# https://www.acmicpc.net/problem/2920

a = "".join(input().split())
if a == "12345678":
    print("ascending")
elif a == "87654321":
    print("descending")
else:
    print("mixed")
