# BOJ 5430 - AC
# 난이도: Gold V
# 푼 날짜: 2021-06-19
# https://www.acmicpc.net/problem/5430

T = int(input())
for i in range(T):
    instr = input()
    input()
    arr = input()
    if len(arr) == 2:
        arr = []
    else:
        arr = list(map(int, arr[1:-1].split(',')))
    left = 0
    right = len(arr) - 1
    rev = False
    
    for inst in instr:
        if inst == 'R':
            rev = not rev
        else:
            if rev:
                right -= 1
            else:
                left += 1

    #print(left, right)
    if right + 1 < left:
        print("error")
    else:
        print("[", end="")
        if rev:
            if left == 0:
                print(*(arr[right::-1]), sep = ',',end='')
            else:
                print(*(arr[right:left-1:-1]), sep=',',end='')
        else:
            print(*(arr[left:right+1]), sep=',',end='')
        print("]")
