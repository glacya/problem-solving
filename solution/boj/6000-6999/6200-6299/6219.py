# BOJ 6219 - 소수의 자격
# 난이도: Silver III
# 푼 날짜: 2022-06-27
# https://www.acmicpc.net/problem/6219

def collect_primes(A, B):
    li = [1]*(B+1)
    for i in range(2, int(B**0.5)+1):
        if li[i]:
            for j in range(i+i, B+1, i):
                li[j] = 0
    prime = [i for i in range(A, B+1) if li[i]]
    return prime

def contains_number(primes, number, lower_limit):
    answer = 0
    for prime in primes:
        if prime < lower_limit:
            continue
        while prime > 0:
            if prime % 10 == number:
                answer += 1
                break
            prime //= 10

    return answer

A, B, D = map(int, input().split())
primes = collect_primes(A, B)
answer = contains_number(primes, D, A)
print(answer)
