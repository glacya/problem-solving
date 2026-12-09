> 원소를 항상 정렬된 상태로 유지하는 셋과 맵(`set`, `map`, `multiset`). 넣기·지우기·찾기가 $O(\log N)$이고, 최솟값·최댓값과 "x 이상의 첫 원소"를 바로 얻는다.

## 언제 쓰나

- 원소가 계속 바뀌면서 정렬된 순서도 필요할 때.
- 최솟값과 최댓값을 **둘 다** 꺼내야 할 때(이중 우선순위 큐).
- "x 이상인 가장 작은 값", "x 미만인 가장 큰 값"을 원소가 바뀌는 중에 물을 때.

## 핵심 아이디어

- `set<int>`: 중복 없이 정렬. `multiset<int>`: 중복 허용. `map<K, V>`: 키로 정렬된 맵.
- 최솟값 `*s.begin()`, 최댓값 `*s.rbegin()` 또는 `*prev(s.end())`.
- `s.lower_bound(x)`(x 이상 첫 원소), `s.upper_bound(x)`(x 초과 첫 원소). 없으면 `s.end()`.
- **multiset에서 하나만 지우기**: `s.erase(s.find(x))`. `s.erase(x)`는 같은 값을 **전부** 지운다.
- 이중 우선순위 큐: `multiset` 하나로 양쪽 끝을 지우면 된다.
- 내부는 균형 이진 탐색 트리(레드-블랙 트리)다.

## 복잡도

삽입·삭제·검색·`lower_bound` 모두 $O(\log N)$. 순회는 $O(N)$. 상수가 커서 같은 일을 배열과 정렬로 할 수 있으면 그쪽이 빠르다.

## 흔한 실수

- `multiset::erase(값)`으로 하나만 지우려다 전부 지우기.
- 빈 셋에서 `*s.begin()`.
- `std::lower_bound(s.begin(), s.end(), x)`를 써서 $O(N)$이 되기. 멤버 함수 `s.lower_bound(x)`를 쓴다.
- 순회 중에 지운 반복자를 계속 쓰기(`it = s.erase(it)`로 받는다).

## 관련 개념

[[hash-map-set]], [[priority-queue]], [[binary-search]]
