# BOJ 11899 - 괄호 끼워넣기
# 난이도: Silver III
# 푼 날짜: 2022-04-29
# https://www.acmicpc.net/problem/11899

s = input()

minima = 0

current = 0

for i in s:

	if i == '(':

		current += 1

	elif i == ')':

		current -= 1

	minima = min(minima, current)

print(current - 2*minima)
