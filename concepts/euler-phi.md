> $\varphi(n)$은 $1$부터 $n$까지 중 $n$과 서로소인 수의 개수다. $n$의 서로 다른 소인수 $p$에 대해 $\varphi(n) = n \prod (1 - \frac{1}{p})$이다.

## 언제 쓰나

- $n$과 서로소인 수의 개수를 직접 묻거나(오일러 피), 기약분수의 개수를 셀 때.
- $\gcd(i, n)$에 관한 합을 $\varphi$로 바꿔 셀 때.
- 오일러 정리 $a^{\varphi(n)} \equiv 1 \pmod n$($\gcd(a, n) = 1$)로 큰 지수를 줄일 때.

## 핵심 아이디어

- $n$을 소인수분해하며 $p$를 찾을 때마다 `result = result / p * (p - 1)`. $\sqrt n$까지만 나눠 보고 남은 수가 1보다 크면 그것도 소인수다. $n \le 10^{12}$이면 $10^6$번이면 된다.
- **여러 개**: 체처럼 `phi[i] = i`로 두고, 소수 $p$마다 그 배수 $m$에 `phi[m] -= phi[m] / p`. $1..N$의 $\varphi$를 한 번에 구한다.
- 성질: $p$가 소수면 $\varphi(p) = p - 1$, $\varphi$는 곱셈적 함수다($\gcd(a,b)=1$이면 $\varphi(ab) = \varphi(a)\varphi(b)$).
- $\sum_{d \mid n} \varphi(d) = n$.

## 복잡도

하나에 $O(\sqrt n)$, $1..N$ 모두 $O(N \log \log N)$.

## 흔한 실수

- `result * (p - 1) / p` 순서로 곱해 넘치기(나눗셈을 먼저 하면 정확히 나누어떨어진다).
- $\sqrt n$까지 나눈 뒤 남은 큰 소인수를 처리하지 않기.
- $\varphi(1) = 1$을 문제 정의에 맞는지 확인하지 않기.

## 관련 개념

[[divisors-primes]], [[sieve]], [[gcd-lcm]], [[modular-arithmetic]], [[inclusion-exclusion]]
