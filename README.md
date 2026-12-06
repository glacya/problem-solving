# problem-solving

BOJ 문제를 고르고, VSCode로 풀고, 제출하고, AC 기록을 커밋하는 개인용 웹 페이지.

## 필요한 것

- Linux 또는 WSL
- `g++` (C++23). BOJ와 같은 GCC 14를 쓰려면 `sudo apt install g++-14` (있으면 채점에 그것을 쓴다), `python3` 3.11+ (venv, pip 사용 가능), `curl`, `git`
- [solved.ac API 키](https://backstage.solved.ac/ko/developer/apps): 앱을 등록해 받는다.
- Node.js는 따로 설치하지 않아도 된다. `setup.sh`가 `.tools/node`에 받는다.

## 설치

```bash
cp .env.example .env    # SOLVEDAC_CLIENT_ID, SOLVEDAC_CLIENT_SECRET, BOJ_HANDLE 채우기
./setup.sh              # .venv 생성, 패키지 설치, 프론트엔드 빌드
```

## 사용법

```bash
./ps.sh                 # 서버를 띄우고 브라우저로 연다 (http://127.0.0.1:8710)
./ps.sh stop            # 끄기
./ps.sh restart         # 다시 띄우기
./ps.sh status          # 실행 중인지
./ps.sh logs            # 로그 보기
```

1. **홈**에서 문제를 뽑거나, 풀다 만 문제 / 나중에 풀기 / 대기 중인 문제를 고른다. 안 푼 문제의 티어와 태그는 보이지 않는다.
2. **C++로 풀기** 또는 **Python으로 풀기**를 누르면 `problems/<번호>/main.cpp`(또는 `main.py`)가 VSCode에서 열린다.
   - 지문은 `problem.md`, 예제는 `inputs/`, `outputs/`에 있다.
   - 영어·한국어가 아닌 지문은 Claude Code(`claude -p`)로 한국어 번역을 만든다. 문제 페이지에서 '한국어 번역 / 원문' 탭으로 바꿔 본다(예제는 번역하지 않는다).
   - 직접 만든 테스트는 `inputs/이름.in`(정답은 `outputs/이름.out`)에 넣는다.
   - 메모는 문제 페이지 옆에 쓴다.
   - 공용 코드는 `lib/`에 두고 `#include "x.cpp"` 또는 `import x`로 쓴다.
3. **제출 준비** 페이지에서 순서대로 진행한다.
   1. 테스트를 실행한다.
   2. 제출 코드를 확인한다.
   3. "제출본 저장 · 복사 · 제출 페이지 열기"를 누르고, BOJ에서 붙여넣어 제출한다.
4. AC가 확인되면 `solution/boj/<1000 단위>/<100 단위>/<번호>.<cpp|py>`(예: `solution/boj/2000-2999/2300-2399/2345.cpp`)와 `history/YYYY-MM.md`가 커밋된다. push는 직접 한다.
   - 서버가 solved.ac에서 자동으로 확인한다.
   - BOJ에서 직접 확인했다면 **직접 AC 처리**를 누른다.

### 예전 소스 모으기

이 도구 없이 푼 문제는 **소스 모으기** 페이지에서 추가한다. 저장하면 `solution/boj/.../<번호>.<확장자>`가 생기고 `history/YYYY-MM.md`가 갱신된다. 커밋은 하지 않으므로 직접 커밋한다.

여러 문제를 연달아 넣을 때는 북마클릿을 쓴다.

1. 소스 모으기 페이지의 **📥 PS 소스 추가**를 Chrome 북마크바로 끌어다 놓는다(한 번만).
2. 목록에서 아무 문제의 **내 제출 ↗**을 연다. BOJ에 그 문제의 내 맞은 제출 목록이 열린다.
3. 넣을 제출의 소스 페이지를 열고 북마크를 누른다. 바로 저장되고 같은 탭이 다음 문제의 내 제출 목록으로 넘어간다. 반복한다.
   - 넣지 않을 문제는 제출 목록에서 북마크를 누르면 건너뛴다.
   - 처음 누를 때 Chrome이 로컬 네트워크 접근을 물으면 허용한다.

한 문제씩 넣을 때는 문제를 누르고 번호, 날짜, 언어, 코드를 직접 넣는다. 소스 페이지에서 Ctrl+U → Ctrl+A → Ctrl+C 한 것을 붙여넣으면 채워진다.

목록은 서버에 저장해 둔다. 새로 푼 문제를 반영하려면 **새로 불러오기**를 누른다.

AC를 받고 마지막 제출일로부터 3일이 지난 문제의 풀이 폴더(`problems/<번호>/`)는 서버가 자동으로 지운다(메모는 남긴다). **기록** 페이지에서 바로 정리할 수도 있다.

`./ps.sh`를 VSCode 터미널에서 실행하면 '풀기' 버튼이 그 VSCode에서 바로 파일을 연다.

WSL에서 띄우면 Windows 작업 관리자에 **PS 서버 :8710 (WSL)**(세부 정보 탭에서는 `ps-server-8710.exe`)로 보이고, 거기서 '작업 끝내기'를 눌러도 서버가 꺼진다. 원하지 않으면 `.env`에 `WINDOWS_PROCESS=0`을 넣는다.
