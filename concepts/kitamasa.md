> $a_n = c_1 a_{n-1} + \dots + c_K a_{n-K}$의 $N$번째 항을, $x^N$을 특성 다항식으로 나눈 나머지로 구한다. 나머지를 분할 정복 거듭제곱으로 구하면 $O(K^2 \log N)$(FFT를 쓰면 $O(K \log K \log N)$)이다.

## 언제 쓰나

- 선형 점화식의 항 수 $K$가 수백~수천이라 행렬 거듭제곱 $O(K^3 \log N)$이 안 될 때.
- [[berlekamp-massey]]로 점화식을 찾은 뒤 $N$번째 항을 구할 때.

## 핵심 아이디어

- 특성 다항식 $P(x) = x^K - c_1 x^{K-1} - \dots - c_K$.
- $x^N \bmod P(x) = \sum_{i<K} r_i x^i$이면 $a_N = \sum r_i a_i$이다. $P(x)$는 "$x^K$를 더 낮은 차수로 바꾸는 규칙"이고, 이 규칙은 점화식 그 자체이기 때문이다.
- $x^N$은 [[fast-exponentiation]]처럼 제곱과 곱셈으로 구하되, 곱할 때마다 $P$로 나눈 나머지를 취해 차수를 $K$ 미만으로 유지한다.
- 다항식 곱셈 $O(K^2)$ + 나머지 $O(K^2)$ → 단계마다 $O(K^2)$, 단계 수 $O(\log N)$.
- 곱셈과 나머지를 [[fft]]로 하면 더 빠르다.

## 복잡도

$O(K^2 \log N)$.

## 흔한 실수

- 특성 다항식의 부호를 틀리기($x^K = \sum c_i x^{K-i}$로 바꾸는 방향).
- 초기항이 $a_0..a_{K-1}$인지 $a_1..a_K$인지 맞추지 않기.
- 나머지 연산 중 음수 처리.

## 관련 개념

[[matrix-exponentiation]], [[fast-exponentiation]], [[berlekamp-massey]], [[fft]], [[modular-arithmetic]]
