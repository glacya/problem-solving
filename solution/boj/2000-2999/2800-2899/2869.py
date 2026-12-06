# BOJ 2869 - 달팽이는 올라가고 싶다
# 난이도: Bronze I
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/2869

a,b,v = map(int,input().split())
print(-int(-(v-a)//(a-b))+1)
