# BOJ 29163 - Счастье Мистера Бина
# 난이도: Bronze V
# 푼 날짜: 2023-12-31
# https://www.acmicpc.net/problem/29163

n = input()
a = map(int, input().split())
b = [0,0]
for x in a:
    b[x % 2] += 1
   
print('Happy' if b[0]>b[1] else 'Sad')
