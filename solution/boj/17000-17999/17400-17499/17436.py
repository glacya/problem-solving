# BOJ 17436 - 소수의 배수
# 난이도: Gold III
# 푼 날짜: 2020-08-08
# https://www.acmicpc.net/problem/17436

a = input().split()  # 소수 수, 최대 수
b = input().split()  # 소수들

n = int(a[0])
m = int(a[1])
b = list(map(int, b))
count = 0
num = 2**n
for i in range(1,num):
    k = format(i,f"0{n}b")
    cal = 1
    pr = 0
    for j in range(len(k)):
        if k[j] == "1":
            cal *= b[j]
            pr += 1
    if pr%2 == 1:
        count += m//cal
    else:
        count -= m//cal

print(count)
