# BOJ 2775 - 부녀회장이 될테야
# 난이도: Bronze I
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/2775

def fac(x):
    if x == 0:
        return 1
    else:
        return x*fac(x-1)

for _ in range(int(input())):
    k = int(input())
    n = int(input())
    print(fac(k+n)//(fac(n-1)*fac(k+1)))
