# BOJ 5597 - 과제 안 내신 분..?
# 난이도: Bronze III
# 푼 날짜: 2023-12-17
# https://www.acmicpc.net/problem/5597

l = [False for i in range(30)]
for i in range(28):
    a = int(input())
    l[a - 1] = True
    
for i in range(30):
    if not l[i]:
        print(i + 1)
