# BOJ 4949 - 균형잡힌 세상
# 난이도: Silver IV
# 푼 날짜: 2020-08-17
# https://www.acmicpc.net/problem/4949

import sys
input = sys.stdin.readline

front = ['(','[']
back = [')',']']
while True:
    k = input().rstrip()
    if k == '.':
        break
    stack = []
    balanced = True
    for c in k:
        if c in front:
            stack.append(c)
        elif c in back:
            try:
                if stack.pop() == front[back.index(c)]:
                    pass
                else:
                    print("no")
                    balanced = False
                    break
            except:
                print("no")
                balanced = False
                break
    if balanced:
        if len(stack) != 0:
            print("no")
        else:
            print("yes")
