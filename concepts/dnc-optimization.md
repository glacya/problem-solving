> $dp[i][j] = \min_{k < j} (dp[i-1][k] + C(k, j))$에서 $j$에 대한 최적 $k$가 $j$가 커질수록 줄지 않으면, 가운데 $j$의 최적 $k$를 먼저 구하고 양쪽을 그 범위로 좁혀 재귀해 한 층을 $O(N \log N)$에 채운다.

## 언제 쓰나

- 배열을 $K$개 구간으로 나누는 비용 최소화처럼 층이 있는 DP(구간 나누기 비용이 $C(k, j)$).
- $C$가 사각 부등식($C(a, c) + C(b, d) \le C(a, d) + C(b, c)$, $a \le b \le c \le d$)을 만족할 때. 이러면 최적 $k$가 단조롭다.
- $O(KN^2)$이 너무 클 때.

## 핵심 아이디어

- `solve(l, r, optl, optr)`: $dp[i][l..r]$을 구하는데 최적 $k$가 $[optl, optr]$ 안에 있다.
- 가운데 $m = (l + r)/2$에 대해 $k \in [optl, \min(m-1, optr)]$를 모두 보고 최적 $opt$를 찾는다.
- `solve(l, m-1, optl, opt)`, `solve(m+1, r, opt, optr)`로 재귀한다.
- 재귀 깊이가 $O(\log N)$이고 깊이마다 보는 $k$의 총수가 $O(N)$이다.
- $C(k, j)$가 $O(1)$에 계산되어야 한다(누적 합 등). 그렇지 않으면 Mo처럼 포인터를 옮기며 계산하는 방법도 있다.

## 복잡도

층 하나에 $O(N \log N)$, 전체 $O(KN \log N)$.

## 흔한 실수

- 최적 $k$가 단조롭다는 조건을 확인하지 않고 쓰기. 작은 입력에서 $O(N^2)$ DP와 비교해 본다.
- 같은 값일 때 최적 $k$를 왼쪽·오른쪽 중 일관되게 고르지 않기.
- 범위 $[optl, optr]$를 $m-1$로 자르지 않아 $k \ge j$를 보기.

## 관련 개념

[[dp-basics]], [[divide-and-conquer]], [[knuth-optimization]], [[cht]], [[aliens-trick]]
