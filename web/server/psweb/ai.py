"""AI 호출은 전부 여기를 거친다 (번역 translate.py, 스페셜 저지 spj.py, 테스트 생성 testgen.py).

쓰는 쪽은 ask_json(작업, 지시문, 입력) 만 부르고, 어떤 AI 인지는 모른다. 다른 서비스로 옮길 때는 .env 만 고친다.
AI 에게 바라는 것은 "지시문과 JSON 을 주면 JSON 객체 하나를 글로 답한다" 뿐이다. 도구, 세션, 구조화 출력처럼
서비스마다 다른 기능은 쓰지 않는다. 결과의 검증은 늘 이 서버가 한다.

AI_PROVIDER (.env)
    claude   (기본) Claude Code CLI. 도구와 설정 없이 `claude -p` 로 실행한다. CLAUDE_BIN 으로 경로를 지정할 수 있다.
    openai   OpenAI 호환 Chat Completions HTTP API (AI_BASE_URL, AI_API_KEY, AI_MODEL). 많은 서비스와
             로컬 서버(Ollama 등)가 이 형식을 지원한다.
    command  그 밖의 CLI (AI_COMMAND). 셸 없이 실행하고, 지시문과 입력을 표준 입력으로 주고, 답을 표준 출력으로 받는다.
             지문은 신뢰할 수 없는 입력이므로 도구(파일, 셸)를 끄는 옵션을 꼭 넣어야 한다.
새 방식이 필요하면 (지시문, 입력, 모델, 제한 시간) → 답(글) 함수를 하나 만들어 PROVIDERS 에 넣는다.

모델: 작업별 설정(TRANSLATE_MODEL, SPJ_MODEL, TESTGEN_MODEL) → AI_MODEL → 그 방식의 기본값.
"""
import glob
import json
import os
import re
import shlex
import shutil
import signal
import subprocess
import urllib.error
import urllib.request

from .config import DATA, env

# 작업: 모델 설정의 이름들 (앞의 것부터)
TASKS = {
    "translate": ("TRANSLATE_MODEL",),
    "spj": ("SPJ_MODEL", "TRANSLATE_MODEL"),
    "testgen": ("TESTGEN_MODEL",),
}
CLAUDE_MODELS = {"translate": "sonnet", "spj": "sonnet", "testgen": "opus"}


class AIError(RuntimeError):
    """AI 를 부르지 못함 (설정, 연결, 인증, 시간 초과 등). 화면에 그대로 보여 준다."""


class BadAnswer(AIError):
    """답은 왔지만 JSON 객체가 아님. 다시 물어볼 만하다. 답의 내용은 담지 않는다."""


def provider():
    return env("AI_PROVIDER", "claude").strip().lower()


def model_for(task):
    """작업에 쓸 모델 이름. 정하지 않았으면 ''."""
    for key in (*TASKS[task], "AI_MODEL"):
        if env(key):
            return env(key)
    return CLAUDE_MODELS[task] if provider() == "claude" else ""


def _run_cli(cmd, text, timeout, environ=None):
    """(종료 코드, 표준 출력, 표준 에러). 저장소의 파일을 읽지 않도록 빈 폴더에서 실행한다."""
    cwd = DATA / "ai"
    cwd.mkdir(parents=True, exist_ok=True)
    try:
        p = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=cwd,
                             env=environ, text=True, encoding="utf-8", errors="replace", start_new_session=True)
    except OSError as e:
        raise AIError(f"AI 명령을 실행하지 못했습니다: {e}") from None
    try:
        out, err = p.communicate(text, timeout=timeout)
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, signal.SIGKILL)       # CLI 가 띄운 자식까지
        except ProcessLookupError:
            pass
        p.communicate()
        raise AIError(f"AI 가 {timeout}초 안에 답하지 않았습니다.") from None
    return p.returncode, out, err


# ---- claude: Claude Code CLI ----

def _claude_bin():
    """PATH 의 claude, 없으면 VSCode 확장에 들어 있는 것 (가장 높은 버전)."""
    if env("CLAUDE_BIN"):
        return env("CLAUDE_BIN")
    if found := shutil.which("claude"):
        return found
    cands = []
    for d in ("~/.vscode-server", "~/.vscode"):
        cands += glob.glob(os.path.expanduser(f"{d}/extensions/anthropic.claude-code-*/resources/native-binary/claude"))

    def ver(p):
        m = re.search(r"claude-code-([\d.]+)", p)
        return [int(x) for x in m.group(1).strip(".").split(".")] if m else []
    return max(cands, key=ver, default=None)


def _claude(prompt, text, model, timeout):
    exe = _claude_bin()
    if not exe:
        raise AIError("claude 실행 파일을 찾지 못했습니다. .env 에 CLAUDE_BIN 을 지정하거나 AI_PROVIDER 를 바꾸세요.")
    # Claude Code 세션 안에서 띄운 서버여도 별개의 세션으로 돌게 한다
    e = {k: v for k, v in os.environ.items() if not (k == "CLAUDECODE" or k.startswith("CLAUDE_CODE_"))}
    cmd = [exe, "-p", "--tools", "", "--strict-mcp-config", "--no-session-persistence", "--setting-sources", "",
           "--output-format", "json", "--model", model, "--system-prompt", prompt]
    rc, out, err = _run_cli(cmd, text, timeout, e)
    try:
        res = json.loads(out)
    except json.JSONDecodeError:
        raise AIError(f"claude 실행 실패 (종료 코드 {rc}): {(err or out).strip()[:300]}") from None
    if res.get("is_error"):
        raise AIError(f"claude 오류: {str(res.get('result'))[:300]}")
    return str(res.get("result", ""))


# ---- openai: OpenAI 호환 HTTP API ----

def _openai(prompt, text, model, timeout):
    base = env("AI_BASE_URL").rstrip("/")
    if not base or not model:
        raise AIError("AI_PROVIDER=openai 에는 .env 의 AI_BASE_URL 과 AI_MODEL 이 필요합니다.")
    headers = {"Content-Type": "application/json", "User-Agent": "ps-web/1.0"}
    if env("AI_API_KEY"):
        headers["Authorization"] = f"Bearer {env('AI_API_KEY')}"
    body = {"model": model, "messages": [{"role": "system", "content": prompt}, {"role": "user", "content": text}]}
    req = urllib.request.Request(f"{base}/chat/completions", json.dumps(body).encode(), headers)
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            res = json.loads(r.read())
        return str(res["choices"][0]["message"]["content"] or "")
    except urllib.error.HTTPError as e:
        raise AIError(f"AI API 오류 (HTTP {e.code}): {e.read(500).decode(errors='replace')[:300]}") from None
    except TimeoutError:
        raise AIError(f"AI 가 {timeout}초 안에 답하지 않았습니다.") from None
    except (OSError, ValueError) as e:          # URLError 는 OSError
        raise AIError(f"AI API 에 연결하지 못했습니다: {e}") from None
    except (KeyError, IndexError, TypeError):
        raise AIError("AI API 의 응답이 OpenAI 호환 형식이 아닙니다.") from None


# ---- command: 그 밖의 CLI ----

def _command(prompt, text, model, timeout):
    try:
        cmd = [a.replace("{model}", model) for a in shlex.split(env("AI_COMMAND"))]
    except ValueError as e:
        raise AIError(f"AI_COMMAND 를 해석하지 못했습니다: {e}") from None
    if not cmd:
        raise AIError("AI_PROVIDER=command 에는 .env 의 AI_COMMAND 가 필요합니다.")
    rc, out, err = _run_cli(cmd, f"{prompt}\n\n===== 입력 (JSON) =====\n{text}\n", timeout)
    if rc != 0:
        raise AIError(f"AI 명령 실패 (종료 코드 {rc}): {err.strip()[:300]}")
    return out


PROVIDERS = {"claude": _claude, "openai": _openai, "command": _command}


def parse_json(answer):
    """답에서 JSON 객체 하나를 꺼낸다. 모델에 따라 붙는 생각 과정, 코드 펜스, 앞뒤 문장은 버린다."""
    answer = re.sub(r"\A\s*<think(?:ing)?>.*?</think(?:ing)?>", "", answer, flags=re.S)
    dec = json.JSONDecoder(strict=False)        # 문자열 안에 줄바꿈을 그대로 쓰는 모델이 있다
    best, i = None, answer.find("{")
    while i >= 0:
        try:
            obj, end = dec.raw_decode(answer, i)
        except json.JSONDecodeError:
            end = i + 1
        else:
            if isinstance(obj, dict) and (best is None or end - i > best[0]):
                best = (end - i, obj)
        i = answer.find("{", end)
    if best is None:
        raise BadAnswer("AI 의 답에서 JSON 을 읽지 못했습니다.")
    return best[1]


def ask_json(task, prompt, payload, timeout=600):
    """지시문(prompt)과 JSON 입력을 주고 JSON 객체 하나를 받는다. 실패하면 AIError."""
    fn = PROVIDERS.get(provider())
    if fn is None:
        raise AIError(f"AI_PROVIDER 는 {', '.join(PROVIDERS)} 중 하나여야 합니다: {provider()!r}")
    return parse_json(fn(prompt, json.dumps(payload, ensure_ascii=False), model_for(task), timeout))
