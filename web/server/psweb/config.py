"""경로와 설정 (.env)."""
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]          # 저장소 루트
PROBLEMS = ROOT / "problems"                          # 문제별 작업 폴더 (VSCode 에서 코딩)
SOLUTIONS = ROOT / "solution"                         # AC 받은 제출본 (커밋 대상)
CONCEPTS = ROOT / "concepts"                          # 개념 위키 (index.md 목록, <슬러그>.md 문서; 사용자가 커밋)
DATA = ROOT / "data"                                  # SQLite 등 로컬 상태
CLIENT_DIST = ROOT / "web" / "client" / "dist"
TEMPLATES = Path(__file__).resolve().parent / "templates"

LANGS = {
    "cpp": {"label": "C++23", "file": "main.cpp", "boj": "C++23"},
    "py": {"label": "Python 3", "file": "main.py", "boj": "Python 3 / PyPy3"},
}

# solution/ 에 넣을 수 있는 언어 (확장자: 이름, 주석 기호). 예전에 푼 소스를 직접 추가할 때 고른다.
# 주석 기호가 None 이면 주석이 없는 언어다(Text: 제출한 텍스트가 곧 출력). 정보 주석 없이 그대로 저장한다.
SOURCE_LANGS = {
    "cpp": ("C++", "//"),
    "c": ("C", "//"),
    "py": ("Python", "#"),
    "java": ("Java", "//"),
    "kt": ("Kotlin", "//"),
    "rs": ("Rust", "//"),
    "go": ("Go", "//"),
    "js": ("JavaScript", "//"),
    "cs": ("C#", "//"),
    "rb": ("Ruby", "#"),
    "swift": ("Swift", "//"),
    "txt": ("Text", None),
}


def _read_env_file():
    out = {}
    path = ROOT / ".env"
    if path.exists():
        for line in path.read_text(encoding="utf-8").splitlines():
            line = line.strip()
            if line and not line.startswith("#") and "=" in line:
                k, v = line.split("=", 1)
                v = v.strip()
                if len(v) >= 2 and v[0] == v[-1] and v[0] in "'\"":     # 값 전체를 감싼 따옴표만 뗀다 (AI_COMMAND)
                    v = v[1:-1]
                out[k.strip()] = v
    return out


def env(key, default=""):
    """환경 변수 → .env 순. .env 는 매번 다시 읽어 서버를 재시작하지 않아도 반영된다."""
    return os.environ.get(key) or _read_env_file().get(key) or default


def normalize_query(q):
    """뽑기 쿼리에 BOJ 한정(oj:boj)과 내가 푼 문제 제외(-@핸들)를 붙인다.

    solved.ac 는 BOJ 외의 저지(DOJ, JUNGOL 등)도 다루므로 oj:boj 가 없으면 다른 저지 문제가 섞인다.
    """
    q = q.strip()
    if "oj:" not in q:
        q += " oj:boj"
    handle = env("BOJ_HANDLE")
    if handle and "-@" not in q:
        q += f" -@{handle}"
    return q.strip()


def default_query():
    return normalize_query(env("SOLVEDAC_QUERY", "*g"))
