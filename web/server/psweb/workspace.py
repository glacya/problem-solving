"""문제 작업 폴더 (problems/<번호>/) 와 VSCode 연동."""
import json
import os
import re
import shutil
import socket
import subprocess
from pathlib import Path

from .config import DATA, LANGS, PROBLEMS, TEMPLATES


def pdir(pid) -> Path:
    return PROBLEMS / str(pid)


def source(pid, lang) -> Path:
    return pdir(pid) / LANGS[lang]["file"]


def ensure_source(pid, lang):
    """풀이 파일이 없으면 템플릿으로 만든다. 이미 있으면 건드리지 않는다."""
    p = source(pid, lang)
    if not p.exists():
        p.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(TEMPLATES / LANGS[lang]["file"], p)
    return p


def read_source(pid, lang) -> str:
    """풀이 파일(main.*) 그대로. 없으면 FileNotFoundError."""
    return source(pid, lang).read_text(encoding="utf-8")


def existing_langs(pid):
    return [lang for lang in LANGS if source(pid, lang).exists()]


# 테스트 이름으로 정하는 카테고리 (채점과 화면의 순서). 어디에도 맞지 않으면 custom (직접 만든 것).
CATEGORIES = ("sample", "auto", "derived", "custom")


def category(name):
    m = re.fullmatch(r"(sample|auto|derived)\d+", name)
    return m.group(1) if m else "custom"


def _test_order(name):
    num = re.search(r"\d+", name)
    return CATEGORIES.index(category(name)), re.sub(r"\d+", "", name), int(num.group()) if num else -1, name


def test_names(d: Path, categories=None):
    """d/inputs/ 의 테스트 이름을 실행 순서대로. categories 를 주면 그 카테고리만."""
    names = [p.stem for p in (d / "inputs").glob("*.in")] if (d / "inputs").is_dir() else []
    return sorted((n for n in names if categories is None or category(n) in categories), key=_test_order)


def tests(pid):
    d = pdir(pid)
    return [{"name": n, "category": category(n), "hasOutput": (d / "outputs" / f"{n}.out").exists()} for n in test_names(d)]


def editor_uri(path: Path):
    """브라우저에서 누르면 VSCode 가 여는 링크. WSL 이면 원격 경로로."""
    distro = os.environ.get("WSL_DISTRO_NAME")
    if distro:
        return f"vscode://vscode-remote/wsl+{distro}{path}"
    return f"vscode://file{path}"


def open_in_editor(path: Path):
    """VSCode 터미널에서 서버를 띄웠다면 `code` 로 바로 연다. 아니면 False (페이지가 링크로 연다)."""
    if not os.environ.get("VSCODE_IPC_HOOK_CLI"):
        return False
    code = next((c for c in os.environ.get("PATH", "").split(os.pathsep)
                 if (Path(c) / "code").is_file() and "remote-cli" in c), None)
    if not code:
        return False
    r = subprocess.run([str(Path(code) / "code"), "-r", "-g", str(path)], capture_output=True, timeout=15)
    return r.returncode == 0


def _ask_extension(source_path: Path, statement: Path):
    """VSCode 확장(web/vscode)에 소스는 1번, 지문은 2번 그룹에 열어 달라고 한다. 열었으면 True."""
    req = {"source": str(source_path), "statement": str(statement) if statement.exists() else None}
    # 창마다 소켓이 하나다. 비정상 종료로 남은 소켓은 연결이 거부되므로 다음 것으로 넘어간다.
    for sock in (DATA / "vscode").glob("*.sock"):
        try:
            with socket.socket(socket.AF_UNIX, socket.SOCK_STREAM) as s:
                s.settimeout(5)
                s.connect(str(sock))
                s.sendall((json.dumps(req) + "\n").encode())
                if json.loads(s.makefile(encoding="utf-8").readline()).get("ok"):
                    return True
        except ConnectionRefusedError:
            sock.unlink(missing_ok=True)
        except (OSError, ValueError):
            pass
    return False


def open_problem(pid, lang):
    """풀이 파일과 problem.md 를 나란히 연다. 확장이 없으면 풀이 파일만 연다."""
    path = source(pid, lang)
    asked = _ask_extension(path, pdir(pid) / "problem.md")
    # 확장으로 열었어도 `code` 를 부른다. 이미 열린 소스 탭으로 가면서 예전처럼 동작한다.
    return open_in_editor(path) or asked
