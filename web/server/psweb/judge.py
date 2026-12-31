"""풀이(main.*)를 문제 폴더의 inputs/ 에 돌려 채점한다.

판정: PASS · WA · RE · TLE · CE · SKIP(정답 파일 없음. 런타임 에러와 강제 종료는 정답이 없어도 실패)
      · CHK(스페셜 저지 체커가 죽거나 시간 초과. 출력의 정답 여부는 모른다)
비교: 줄 끝 공백/탭 1개, 파일 끝 빈 줄 1개, 마지막 개행 유무, CRLF 는 무시한다 (대부분의 OJ 와 같이).
      스페셜 저지 문제는 spj.mode 에 따라 실수 오차 비교(float)나 자동 생성 체커(checker)로 판정한다.
시간: 시간 제한을 넘기면 TLE, 제한의 5배(최소 5초)에서 강제 종료한다.
"""
import hashlib
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

from . import spj, workspace
from .config import env


def _lines(text):
    ls = text.replace("\r\n", "\n").split("\n")
    if ls and ls[-1] == "":
        ls.pop()
    if ls and ls[-1] == "":       # 파일 끝 빈 줄 1개 허용
        ls.pop()
    return ls


def _norm(line):
    return line[:-1] if line.endswith((" ", "\t")) else line     # 줄 끝 공백 1개 허용


def compare(expected, got):
    """같으면 None, 다르면 첫 차이 설명."""
    e, g = _lines(expected), _lines(got)
    if list(map(_norm, e)) == list(map(_norm, g)):
        return None
    for i in range(max(len(e), len(g))):
        if i >= len(e):
            return f"{i + 1}번째 줄: 출력이 더 김 (정답 {len(e)}줄, 출력 {len(g)}줄)"
        if i >= len(g):
            return f"{i + 1}번째 줄: 출력이 일찍 끝남 (정답 {len(e)}줄, 출력 {len(g)}줄)"
        if _norm(e[i]) != _norm(g[i]):
            return f"{i + 1}번째 줄: 정답 {e[i]!r}, 출력 {g[i]!r}"
    return "알 수 없는 차이"


TIME_BIN = "/usr/bin/time" if os.path.exists("/usr/bin/time") else None


def _exit_reason(rc):
    """GNU time 은 시그널로 죽은 자식을 128+N 으로, 직접 실행은 -N 으로 알려준다."""
    sig = -rc if rc < 0 else rc - 128 if TIME_BIN and rc > 128 else 0
    if sig:
        try:
            return f"{signal.Signals(sig).name} (exit {rc})"
        except ValueError:
            pass
    return f"exit code {rc}"


ERR_PREVIEW = 4000                  # 화면에 보내는 stderr 앞부분 (글자)
ERR_SAVE = 10 * 1024 * 1024         # 파일로 남기는 stderr 의 최대 크기 (무한 루프의 디버그 출력 대비)


def _save_stderr(ferr, err_path):
    """stderr 를 err_path 에 ERR_SAVE 바이트까지 남긴다. 비었으면 이전 채점의 파일을 지운다."""
    ferr.seek(0)
    data = ferr.read(ERR_SAVE)
    if data:
        err_path.write_bytes(data)
    else:
        err_path.unlink(missing_ok=True)


def _run(cmd, in_path, out_path, kill_s, err_path=None):
    """(종료 코드 또는 'timeout', ms, 최대 메모리 KB, stderr 앞부분, stderr 전체 바이트 수).

    err_path 를 주면 stderr 를 그 파일에 남긴다.

    메모리는 GNU time 으로 잰다. 이 프로세스에서 바로 잰 rusage 는 exec 직전의
    (fork 된 Python) 메모리까지 포함해 실제보다 크게 나온다.
    """
    with tempfile.TemporaryDirectory() as tmp, open(in_path, "rb") as fin, open(out_path, "wb") as fout, \
            open(os.path.join(tmp, "err"), "w+b") as ferr:
        mem_file = os.path.join(tmp, "mem")
        full = [TIME_BIN, "-f", "%M", "-o", mem_file, *cmd] if TIME_BIN else cmd
        t0 = time.monotonic()
        p = subprocess.Popen(full, stdin=fin, stdout=fout, stderr=ferr, start_new_session=True)
        killed = threading.Event()

        def kill():
            killed.set()
            try:
                os.killpg(p.pid, signal.SIGKILL)       # time 과 풀이 프로세스를 함께 끝낸다
            except ProcessLookupError:
                pass

        timer = threading.Timer(kill_s, kill)
        timer.start()
        _, status, usage = os.wait4(p.pid, 0)
        timer.cancel()
        ms = int((time.monotonic() - t0) * 1000)
        p.returncode = rc = os.waitstatus_to_exitcode(status)
        mem = usage.ru_maxrss
        if TIME_BIN:
            try:
                mem = int(open(mem_file).read().split()[-1])
            except (OSError, ValueError, IndexError):
                pass
            # GNU time 은 자식이 시그널로 죽으면 "Command terminated by signal N" 을 출력하고 128+N 으로 끝난다
            ferr.seek(0)
            err = ferr.read(8000).decode(errors="replace")
            err = "\n".join(ln for ln in err.splitlines() if not ln.startswith("Command "))
        else:
            ferr.seek(0)
            err = ferr.read(8000).decode(errors="replace")
        err_size = os.fstat(ferr.fileno()).st_size
        if err_path:
            _save_stderr(ferr, err_path)
    return ("timeout" if killed.is_set() else rc), ms, mem, err, err_size


def cxx():
    """C++ 컴파일러: .env 의 CXX → g++-14 (BOJ C++23 과 같은 GCC 14.2) → g++."""
    return env("CXX") or shutil.which("g++-14") or "g++"


def check(mode, in_path, exp_path, out_path):
    """정답이면 None, 아니면 (판정, 이유)."""
    expected = exp_path.read_text(encoding="utf-8", errors="replace")
    got = out_path.read_text(encoding="utf-8", errors="replace")
    if mode["kind"] == "float":
        msg = spj.compare_float(expected, got, mode.get("abs"), mode.get("rel"))
        return ("WA", msg) if msg else None
    if mode["kind"] == "checker":
        rc, msg = spj.run_checker(Path(mode["path"]), in_path, exp_path, out_path)
        if rc == 0:
            return None
        if rc == 1:
            return "WA", f"체커: {msg}" if msg else "체커가 오답으로 판정"
        return "CHK", f"체커 오류 ({rc}): {msg}"
    msg = compare(expected, got)
    return ("WA", msg) if msg else None


def kill_seconds(tl_ms):
    return max(5.0, tl_ms * 5 / 1000)


def compile_code(code: str, lang: str, work: Path):
    """work 에서 컴파일(문법 검사)한다. ({"ok", "ms", "log"}, 실행 명령)."""
    if lang == "cpp":
        (work / "main.cpp").write_text(code, encoding="utf-8")
        t0 = time.monotonic()
        # BOJ 의 C++23 과 같은 표준(gnu++23, GNU 확장 포함). ONLINE_JUDGE 는 정의하지 않는다 (로컬 디버그 출력용).
        c = subprocess.run([cxx(), "-std=gnu++23", "-O2", "-o", str(work / "main"), str(work / "main.cpp")],
                           capture_output=True, text=True)
        ms, cmd = int((time.monotonic() - t0) * 1000), [str(work / "main")]
    else:
        (work / "main.py").write_text(code, encoding="utf-8")
        c = subprocess.run([sys.executable, "-m", "py_compile", str(work / "main.py")], capture_output=True, text=True)
        ms, cmd = 0, [os.environ.get("PS_PYTHON", shutil.which("python3") or sys.executable), str(work / "main.py")]
    return {"ok": c.returncode == 0, "ms": ms, "log": c.stderr[-8000:]}, cmd


def run_test(cmd, in_path: Path, exp_path: Path, out_path: Path, tl_ms, kill_s, mode, err_path=None):
    """테스트 하나. {"status", "reason", "ms", "memKb", "stderr", "stderrCut"}. 출력은 out_path 에 남는다.

    err_path 를 주면 stderr 도 그 파일에 남긴다. stderr 가 화면에 보낼 길이를 넘으면 stderrCut 에
    {"size": 전체 바이트, "saved": 파일에 남긴 바이트, "path"}를 넣는다 (아니면 None).
    """
    rc, ms, mem, err, err_size = _run(cmd, in_path, out_path, kill_s, err_path)
    cut = None
    if err_path and (err_size > 8000 or len(err) > ERR_PREVIEW):
        cut = {"size": err_size, "saved": min(err_size, ERR_SAVE), "path": str(err_path)}
    reason, status = "", "PASS"
    if rc == "timeout":
        status, reason = "TLE", f"{kill_s:g}초 안에 끝나지 않아 강제 종료"
    elif rc != 0:
        status, reason = "RE", _exit_reason(rc)
    elif not exp_path.exists():
        status = "SKIP"
    elif bad := check(mode, in_path, exp_path, out_path):
        status, reason = bad
    elif ms > tl_ms:
        status, reason = "TLE", f"{ms} ms > 제한 {tl_ms} ms (출력은 정답)"
    return {"status": status, "reason": reason, "ms": ms, "memKb": mem, "stderr": err[:ERR_PREVIEW], "stderrCut": cut}


def judge(pdir: Path, code: str, lang: str, tl_ms: int, mode=None, categories=None):
    """채점 진행을 이벤트로 하나씩 낸다 (화면이 끝난 테스트부터 바로 보여 주도록).

    {"type": "compile", "lang", "limitMs", "mode", "codeHash", "compile": {...}, "tests": [{"name", "category"}...]}
                                                                                 컴파일이 끝나면 (실패하면 tests 는 [])
    {"type": "result", ...테스트 결과}                                           테스트 하나가 끝날 때마다, tests 순서대로
    {"type": "done"}                                                             마지막

    categories (workspace.CATEGORIES 의 일부)를 주면 그 테스트만 돌린다. codeHash 는 화면이 다른 카테고리의
    이전 결과를 함께 보여도 되는지(같은 코드로 돌린 것인지) 판단하는 데 쓴다.
    """
    mode = mode or {"kind": "exact"}
    inputs, outputs, answers = pdir / "inputs", pdir / "outputs", pdir / "answers"
    answers.mkdir(exist_ok=True)
    kill_s = kill_seconds(tl_ms)
    work = Path(tempfile.mkdtemp())
    try:
        comp, cmd = compile_code(code, lang, work)
        names = workspace.test_names(pdir, categories) if comp["ok"] else []
        yield {"type": "compile", "lang": lang, "limitMs": tl_ms, "mode": mode["kind"], "compile": comp,
               "codeHash": hashlib.sha256(code.encode()).hexdigest()[:16],
               "tests": [{"name": n, "category": workspace.category(n)} for n in names]}

        for name in names:
            in_path, exp_path, out_path = inputs / f"{name}.in", outputs / f"{name}.out", answers / f"{name}.out"
            res = run_test(cmd, in_path, exp_path, out_path, tl_ms, kill_s, mode, answers / f"{name}.err")
            if res["stderrCut"]:
                res["stderrCut"]["editorUri"] = workspace.editor_uri(Path(res["stderrCut"]["path"]))
            yield {
                "type": "result", "name": name, **res,
                "input": in_path.read_text(encoding="utf-8", errors="replace")[:4000],
                "expected": exp_path.read_text(encoding="utf-8", errors="replace")[:4000] if exp_path.exists() else None,
                "output": out_path.read_text(encoding="utf-8", errors="replace")[:4000],
            }
        yield {"type": "done"}
    finally:
        shutil.rmtree(work, ignore_errors=True)
