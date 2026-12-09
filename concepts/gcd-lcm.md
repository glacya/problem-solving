> 최대공약수는 유클리드 호제법 $\gcd(a, b) = \gcd(b, a \bmod b)$로 $O(\log \min(a,b))$에 구한다. 최소공배수는 $\mathrm{lcm}(a,b) = a / \gcd(a,b) \cdot b$.

## 언제 쓰나

- 분수를 기약분수로 만들 때, 비율을 가장 간단하게 만들 때.
- 주기가 다른 것들이 동시에 맞는 때(최소공배수): 신호등, 달력, 톱니바퀴.
- 여러 수 전체의 GCD: 차이들의 GCD로 "공통으로 나누는 수"를 찾기.

## 핵심 아이디어

- **유클리드 호제법**: $a$와 $b$의 공약수는 $b$와 $a \bmod b$의 공약수와 같다. $b = 0$이 되면 $a$가 답이다.
  `long long g(long long a, long long b) { return b ? g(b, a % b) : a; }`
- C++17부터 `std::gcd`, `std::lcm`(`<numeric>`)이 있다.
- 여러 수: `g = gcd(g, x)`를 차례로. LCM도 마찬가지.
- $\gcd(a, b) \cdot \mathrm{lcm}(a, b) = a \cdot b$.

## 복잡도

$O(\log \min(a, b))$. 나머지가 두 단계마다 절반 이하로 줄어든다.

## 흔한 실수

- `a * b / gcd(a, b)`로 LCM을 구하다 곱셈에서 넘치기. 먼저 나눈다: `a / gcd(a, b) * b`.
- 여러 수의 LCM이 금방 커지는 것을 놓치기(`long long`도 넘을 수 있다).
- 0이 섞인 경우: $\gcd(a, 0) = a$.

## 관련 개념

[[divisors-primes]], [[modular-arithmetic]], [[integer-types]]
