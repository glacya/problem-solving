# BOJ 6571 - 피보나치 수의 개수
# 난이도: Silver III
# 푼 날짜: 2023-05-27
# https://www.acmicpc.net/problem/6571

f = [1, 2]
while True:
    f.append(f[-2] + f[-1])
    if f[-1] > 10 ** 100:
        break

while True:
    a, b = map(int, input().split())
    
    if a == 0 and b == 0:
        break
    
    ac = 0
    while f[ac] < a:
        ac += 1
    
    bc = 0
    while f[bc] < b + 1:
        bc += 1
    
    print(bc - ac)
