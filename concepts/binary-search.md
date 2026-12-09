> 정렬된 범위에서 찾는 값을 절반씩 줄여 가며 찾는 방법. $O(\log N)$이라 $10^{18}$ 범위도 60번 안에 끝난다.

## 언제 쓰나

- 정렬된 배열에서 값이 있는지, 몇 개인지, 어디에 들어가야 하는지 물을 때.
- 질문이 많아서($M$개) 매번 전부 훑으면($O(NM)$) 느릴 때 → 정렬 한 번 + 질문마다 $O(\log N)$.
- "조건을 만족하는 최솟값/최댓값" 찾기로 넓히면 [[parametric-search]]가 된다.

## 핵심 아이디어

- 표준 함수(정렬된 범위에서):
  - `lower_bound(a.begin(), a.end(), x)` — $x$ **이상**인 첫 위치.
  - `upper_bound(a.begin(), a.end(), x)` — $x$ **초과**인 첫 위치.
  - $x$의 개수 = `upper_bound - lower_bound`. 있는지 = `binary_search(...)`.
- 직접 짤 때는 **반열린 구간** 규칙 하나로 통일한다. 예: "`lo`는 항상 조건 거짓, `hi`는 항상 조건 참"으로 두고 `while (lo + 1 < hi) { mid = (lo + hi) / 2; (조건(mid) ? hi : lo) = mid; }`. 끝나면 `hi`가 조건을 만족하는 첫 값이다.
- 핵심 전제는 **단조성**: 어느 지점을 기준으로 앞은 모두 거짓, 뒤는 모두 참이어야 한다.

## 복잡도

질문 하나에 $O(\log N)$. 정렬이 필요하면 처음에 $O(N \log N)$.

## 흔한 실수

- 정렬하지 않은 배열에 `lower_bound`.
- 직접 짠 이분 탐색에서 `lo`, `hi` 갱신 규칙이 섞여 무한 루프.
- `(lo + hi) / 2`가 `int` 범위를 넘기(큰 범위면 `long long` 또는 `lo + (hi - lo) / 2`).
- `set`/`map`에서 `std::lower_bound(s.begin(), s.end(), x)`를 쓰기 — $O(N)$이다. `s.lower_bound(x)`를 쓴다.

## 관련 개념

[[parametric-search]], [[sorting]], [[coordinate-compression]], [[hash-map-set]]
