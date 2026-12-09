> 원소를 정해진 순서로 늘어놓는 것. C++에서는 `std::sort`로 $O(N \log N)$에 끝나고, 정렬만으로 문제가 훨씬 단순해지는 경우가 많다.

## 언제 쓰나

- 출력을 순서대로 내야 할 때.
- 정렬하면 "인접한 것끼리만 보면 된다", "앞에서부터 고르면 된다"처럼 구조가 생길 때. 그리디, 이분 탐색, 두 포인터 앞에는 대개 정렬이 있다.
- 중복 제거(`sort` 후 `unique`).

## 핵심 아이디어

- `sort(a.begin(), a.end());` 오름차순, `sort(a.begin(), a.end(), greater<>());` 내림차순.
- `pair`와 `tuple`은 첫 원소부터 차례로 비교한다. 여러 기준 정렬은 이걸로 거의 해결된다.
- 비교 함수(람다):
  `sort(v.begin(), v.end(), [](const auto& a, const auto& b) { if (a.len != b.len) return a.len < b.len; return a.s < b.s; });`
- **안정 정렬** `stable_sort`: 비교 결과가 같은 원소의 원래 순서를 유지한다. "나이가 같으면 가입한 순서대로" 같은 조건에 쓴다.
- 중복 제거: `sort` 후 `a.erase(unique(a.begin(), a.end()), a.end());`.

## 복잡도

$O(N \log N)$. 비교 함수 비용이 곱해지므로 문자열 비교는 길이만큼 더 든다.

## 흔한 실수

- 비교 함수에 `<=`를 쓰기. 같은 원소에 `true`를 돌려주면 정의되지 않은 동작(런타임 에러가 나기도 한다). 항상 "엄격히 작다"로 쓴다.
- 비교 함수에서 큰 객체를 값으로 받아 매번 복사하기(`const auto&`로 받는다).
- 안정성이 필요한데 `sort`를 쓰기.

## 관련 개념

[[counting-sort]], [[binary-search]], [[greedy]], [[two-pointers]], [[coordinate-compression]]
