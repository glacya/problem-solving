> 유클리드 호제법을 거꾸로 따라가면 $\gcd(a, b)$뿐 아니라 $ax + by = \gcd(a, b)$를 만족하는 정수 $x, y$도 구할 수 있다. 법이 소수가 아닐 때의 역원과 일차 부정방정식에 쓴다.

## 언제 쓰나

- 모듈러 역원이 필요한데 법이 소수가 아닐 때($\gcd(a, m) = 1$이면 $ax \equiv 1 \pmod m$의 $x$).
- $ax + by = c$의 정수해, 또는 해 중 조건(양수, 범위)을 만족하는 것(캔디 분배 등).
- [[crt]]에서 두 합동식을 합칠 때.

## 핵심 아이디어

- $\gcd(a, b) = \gcd(b, a \bmod b)$. 재귀에서 $b x' + (a \bmod b) y' = g$를 얻으면, $a \bmod b = a - \lfloor a/b \rfloor b$이므로 $x = y'$, $y = x' - \lfloor a/b \rfloor y'$.
- 기저: $b = 0$이면 $x = 1, y = 0, g = a$.
- **$ax + by = c$**: $g \nmid c$면 해가 없다. 있으면 기본 해에 $c/g$를 곱하고, 모든 해는 $x + k \cdot \frac{b}{g}$, $y - k \cdot \frac{a}{g}$이다. 이걸로 범위 조건에 맞는 $k$를 고른다.
- **역원**: $ax + my = 1$의 $x$를 $m$으로 나눈 나머지(음수면 $m$을 더한다).

## 복잡도

$O(\log \min(a, b))$.

## 흔한 실수

- 음수 해를 그대로 두기. 마지막에 $(x \bmod m + m) \bmod m$으로 맞춘다.
- $c/g$를 곱하면서 넘치기(`__int128`).
- 일반해의 증가량을 $b$로 써서(정확히는 $b/g$) 해를 놓치기.

## 관련 개념

[[gcd-lcm]], [[modular-inverse]], [[crt]], [[modular-arithmetic]]
