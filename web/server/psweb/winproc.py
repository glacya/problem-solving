"""WSL 에서 띄운 서버를 Windows 작업 관리자에서도 보고 끌 수 있게 하는 Windows 쪽 대리 프로세스.

WSL2 의 Linux 프로세스는 작업 관리자에 따로 보이지 않는다(가상 머신 전체가 VmmemWSL 하나로 보인다).
그래서 서버가 뜰 때 작은 Windows 프로그램 data/win/ps-server-<포트>.exe 를 WSL interop 으로 띄우고 수명을 묶는다.
- 작업 관리자에 "PS 서버 :<포트> (WSL)"(세부 정보 탭에서는 ps-server-<포트>.exe)로 보인다.
- 그 프로세스를 끝내면 서버가 SIGTERM 으로 스스로 꺼진다(정상 종료와 같다).
- 서버가 꺼지면(강제 종료 포함) 표준 입력 파이프가 닫히므로 Windows 프로세스도 끝난다.
exe 는 Windows 에 기본으로 있는 .NET Framework 컴파일러(csc.exe)로 처음 한 번 만든다.
WSL 이 아니거나, .env 의 WINDOWS_PROCESS=0 이면 아무것도 하지 않는다. ps.sh dev(--reload)에서도 끈다.
"""
import logging
import os
import signal
import subprocess
import threading
from pathlib import Path

from .config import DATA, env

log = logging.getLogger("psweb.winproc")
CSC = Path("/mnt/c/Windows/Microsoft.NET/Framework64/v4.0.30319/csc.exe")
INTEROP = Path("/proc/sys/fs/binfmt_misc/WSLInterop")

# 표준 입력이 닫힐 때까지(= 서버가 살아 있는 동안) 기다리기만 한다. 창은 없다(winexe).
SOURCE = """using System;
using System.Reflection;
[assembly: AssemblyTitle("PS 서버 :{port} (WSL)")]
[assembly: AssemblyProduct("PS 서버")]
[assembly: AssemblyDescription("끝내면 WSL 의 PS 서버(127.0.0.1:{port})가 꺼집니다.")]
class PsServer {{
    static void Main() {{
        try {{ while (Console.In.Read() != -1) {{ }} }} catch {{ }}
    }}
}}
"""

_proc = None
_stopping = threading.Event()


def enabled():
    return INTEROP.exists() and CSC.exists() and env("WINDOWS_PROCESS", "1") != "0"


def build(port):
    """data/win/ps-server-<포트>.exe 를 만든다(소스가 그대로면 다시 만들지 않는다)."""
    d = DATA / "win"
    d.mkdir(parents=True, exist_ok=True)
    src, exe = d / f"ps-server-{port}.cs", d / f"ps-server-{port}.exe"
    code = SOURCE.format(port=port)
    if exe.exists() and src.exists() and src.read_text(encoding="utf-8-sig") == code:
        return exe
    src.write_text(code, encoding="utf-8-sig")       # BOM: csc 가 한글을 UTF-8 로 읽게
    r = subprocess.run([str(CSC), "/nologo", "/target:winexe", f"/out:{exe.name}", src.name],
                       cwd=d, capture_output=True, timeout=60)
    if r.returncode != 0 or not exe.exists():
        raise RuntimeError(r.stdout.decode("cp949", "replace").strip()[:300])
    exe.chmod(0o755)
    return exe


def _wait(proc):
    proc.wait()
    if not _stopping.is_set():
        log.info("Windows 쪽 프로세스가 끝나서(작업 관리자 등) 서버를 끕니다.")
        os.kill(os.getpid(), signal.SIGTERM)


def start():
    global _proc
    if not enabled():
        return
    port = os.environ.get("PS_PORT", "8710")
    try:
        exe = build(port)
        _proc = subprocess.Popen([str(exe), "--port", port], stdin=subprocess.PIPE,
                                 stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except Exception as e:  # noqa: BLE001 — 없어도 서버는 돌아야 한다
        log.warning("Windows 쪽 프로세스를 띄우지 못했습니다: %s", e)
        return
    _stopping.clear()
    threading.Thread(target=_wait, args=(_proc,), name="winproc", daemon=True).start()
    log.info("Windows 작업 관리자에 'PS 서버 :%s (WSL)'(%s)로 보입니다.", port, exe.name)


def stop():
    if _proc is None:
        return
    _stopping.set()
    try:
        _proc.stdin.close()          # Windows 쪽이 EOF 를 받고 끝난다
        _proc.wait(3)
    except Exception:  # noqa: BLE001
        _proc.kill()
