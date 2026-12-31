"""FastAPI 앱: /api/* 와 빌드된 프론트엔드(web/client/dist).

    .venv/bin/python -m uvicorn psweb.app:app --app-dir web/server --port 8710

127.0.0.1 에서만 쓰는 개인용 서버다. 다른 사이트가 이 서버로 요청을 보내지 못하도록
Host / Origin 을 확인하고, 상태를 바꾸는 요청은 JSON 만 받는다.
"""
import json
import logging
from contextlib import asynccontextmanager
from pathlib import Path

from fastapi import FastAPI, HTTPException, Request
from fastapi.responses import FileResponse, JSONResponse, Response, StreamingResponse
from pydantic import BaseModel

from . import backfill, boj, cleanup, concepts, gitops, db, judge, solvedac, spj, testgen, translate, watcher, winproc, workspace
from .config import CLIENT_DIST, LANGS, SOURCE_LANGS, default_query, env, normalize_query

logging.basicConfig(level=logging.INFO, format="%(asctime)s %(name)s %(levelname)s %(message)s")


@asynccontextmanager
async def lifespan(_app):
    moved = gitops.migrate_layout()     # solution/ 폴더 구조가 바뀌었으면 옮긴다
    if moved:
        logging.getLogger("psweb").info("solution 파일 %d개를 새 폴더 구조로 옮겼습니다.", len(moved))
    watcher.start()        # 서버가 꺼져 있던 동안 남은 AC 확인도 이어서 한다
    winproc.start()        # WSL 이면 Windows 작업 관리자에서도 보이고 끌 수 있게
    yield
    winproc.stop()
    watcher.stop()


app = FastAPI(title="ps", lifespan=lifespan)

LOCAL_HOSTS = ("127.0.0.1", "localhost")

# BOJ 페이지에서 누르는 북마클릿만 부를 수 있는 경로 (다른 사이트는 여전히 막는다).
BOJ_ORIGINS = ("https://www.acmicpc.net", "https://acmicpc.net")
BOJ_PATHS = ("/api/backfill/page", "/api/backfill/next")


def _cors(resp, origin):
    resp.headers["Access-Control-Allow-Origin"] = origin
    resp.headers["Vary"] = "Origin"
    return resp


@app.middleware("http")
async def local_only(request: Request, call_next):
    host = (request.headers.get("host") or "").rsplit(":", 1)[0]
    origin = request.headers.get("origin")
    if host not in LOCAL_HOSTS:
        return JSONResponse({"detail": "local only"}, status_code=403)          # DNS rebinding 방지
    if origin in BOJ_ORIGINS and request.url.path in BOJ_PATHS:
        if request.method == "OPTIONS":       # CORS 사전 요청 (+ Chrome 의 로컬 네트워크 접근)
            resp = Response(status_code=204)
            resp.headers["Access-Control-Allow-Methods"] = "GET, POST"
            resp.headers["Access-Control-Allow-Headers"] = "Content-Type"
            resp.headers["Access-Control-Allow-Private-Network"] = "true"
            resp.headers["Access-Control-Max-Age"] = "600"
            return _cors(resp, origin)
        if request.method == "POST" and not (request.headers.get("content-type") or "").startswith("application/json"):
            return _cors(JSONResponse({"detail": "json only"}, status_code=415), origin)
        return _cors(await call_next(request), origin)
    if request.method not in ("GET", "HEAD"):
        if origin and origin.split("://", 1)[-1].rsplit(":", 1)[0] not in LOCAL_HOSTS:
            return JSONResponse({"detail": "cross-origin"}, status_code=403)
        if not (request.headers.get("content-type") or "").startswith("application/json"):
            return JSONResponse({"detail": "json only"}, status_code=415)
    return await call_next(request)


# ---- 직렬화: 안 푼 문제의 티어/태그는 내보내지 않는다 ----

def public(p):
    if p is None:
        return None
    solved = p["status"] == "solved"
    out = {k: p[k] for k in ("id", "title", "status", "reason", "source", "language", "time_limit", "memory_limit",
                             "added_at", "updated_at", "started_at", "submitted_at", "solved_at", "commit_log")}
    out["level"] = p["level"] if solved else None
    out["tags"] = p["tags"] if solved else None
    out["watching"] = bool(p["watch_until"] and p["watch_until"] > db.now() and not solved)
    out["watch_until"] = p["watch_until"] if out["watching"] else None
    return out


def need(pid):
    p = db.get(pid)
    if p is None:
        raise HTTPException(404, f"{pid} 는 기록에 없습니다.")
    return p


def need_lang(lang):
    if lang not in LANGS:
        raise HTTPException(400, f"lang 은 {', '.join(LANGS)} 중 하나")
    return lang


def add_problem(pid, meta=None, source="", presolved=None):
    """BOJ 에서 지문을 받고(캐시 우선) 기록에 넣는다. solved.ac 메타가 없으면 따로 받는다."""
    st = boj.fetch(pid)
    translate.ensure(pid, st)      # 영어·한국어가 아니면 백그라운드로 번역한다
    spj.ensure(pid, st)            # 스페셜 저지면 백그라운드로 채점 방식을 만든다 (기다리지 않는다)
    if meta is None:
        try:
            meta = solvedac.problem(pid) or {}
        except solvedac.ApiError:
            meta = {}
    fields = {"title": st["title"], "time_limit": st["timeLimit"], "memory_limit": st["memoryLimit"]}
    for k in ("level", "tags", "solved_count"):
        if meta.get(k) is not None:
            fields[k] = meta[k]
    if db.get(pid) is None:
        fields["source"] = source
        if presolved is not None:     # 이미 푼 문제였는지: 다른 기기 동기화(watcher.sync_solved_elsewhere)에서 뺀다
            fields["presolved"] = presolved
    return db.upsert(pid, **fields)


def api_error(fn):
    """외부 서비스 오류를 4xx/5xx 로."""
    import functools

    @functools.wraps(fn)
    def wrap(*a, **kw):
        try:
            return fn(*a, **kw)
        except solvedac.ApiError as e:
            raise HTTPException(400 if e.status in (0, 400) else 502, str(e)) from None
        except boj.BojError as e:
            raise HTTPException(502, str(e)) from None
        except testgen.TestgenError as e:
            raise HTTPException(400, str(e)) from None
        except backfill.BackfillError as e:
            raise HTTPException(e.status, str(e)) from None
        except concepts.ConceptError as e:
            raise HTTPException(e.status, str(e)) from None
    return wrap


# ---- 설정 ----

@app.get("/api/health")
def health():
    return {"ok": True}


@app.get("/api/settings")
def settings():
    return {
        "handle": env("BOJ_HANDLE"),
        "hasKey": bool(env("SOLVEDAC_CLIENT_ID") and env("SOLVEDAC_CLIENT_SECRET")),
        "defaultQuery": default_query(),
        "langs": [{"id": k, "label": v["label"], "boj": v["boj"]} for k, v in LANGS.items()],
        "sourceLangs": [{"id": k, "label": v[0]} for k, v in SOURCE_LANGS.items()],
    }


# ---- 문제 목록 / 추가 ----

@app.get("/api/problems")
def problems():
    return [public(p) for p in db.list_all()]


class Draw(BaseModel):
    n: int = 1
    query: str | None = None


@app.post("/api/draw")
@api_error
def draw(body: Draw):
    if not 1 <= body.n <= 20:
        raise HTTPException(400, "n 은 1~20")
    query = normalize_query(body.query) if (body.query or "").strip() else default_query()
    picked = solvedac.random_problems(query, body.n)
    if not picked:
        raise HTTPException(404, f"'{query}' 에 맞는 문제가 없습니다.")
    added, failed = [], []
    for m in picked:                  # 한 문제가 실패해도 나머지는 넣는다
        try:
            # 뽑기 쿼리는 -@핸들 이 붙어 있어 안 푼 문제만 나온다
            added.append(public(add_problem(m["id"], m, source=f"rand: {query}", presolved=0 if "-@" in query else None)))
        except boj.BojError as e:
            failed.append({"id": m["id"], "error": str(e)})
    if not added:
        raise HTTPException(502, "; ".join(f["error"] for f in failed))
    return {"query": query, "added": added, "failed": failed}


class AddById(BaseModel):
    id: int


@app.post("/api/problems")
@api_error
def add(body: AddById):
    presolved = None
    if env("BOJ_HANDLE") and db.get(body.id) is None:
        presolved = int(solvedac.solved_by(body.id, env("BOJ_HANDLE")))
    return public(add_problem(body.id, source="manual", presolved=presolved))


@app.post("/api/sync")
@api_error
def sync():
    """다른 기기에서 푼 문제를 AC 로 옮긴다 (홈을 열 때 한 번)."""
    return {"solved": watcher.sync_solved_elsewhere()}


# ---- 문제 하나 ----

@app.get("/api/problems/{pid}")
def detail(pid: int):
    p = need(pid)
    st = boj.load(pid)
    lang = p["language"]
    return {
        "problem": public(p),
        "statement": st,
        "tests": workspace.tests(pid),
        "langs": workspace.existing_langs(pid),
        "dir": str(workspace.pdir(pid)),
        "editorUri": workspace.editor_uri(workspace.source(pid, lang)),
    }


@app.get("/api/problems/{pid}/translation")
def get_translation(pid: int):
    """지문 번역. 필요한데 아직 없으면(서버가 번역 중에 꺼졌던 경우 등) 여기서 시작한다."""
    need(pid)
    st = boj.load(pid)
    translate.ensure(pid, st)
    return translate.status(pid, st)


@app.post("/api/problems/{pid}/translate")
def retry_translation(pid: int):
    need(pid)
    st = boj.load(pid)
    if not translate.needed(st):
        raise HTTPException(400, "번역할 필요가 없는 지문입니다 (영어 또는 한국어).")
    translate.ensure(pid, st, retry=True)
    return translate.status(pid, st)


@app.get("/api/problems/{pid}/spj")
def get_spj(pid: int):
    """스페셜 저지 채점 방식. 필요한데 아직 없으면(서버가 도중에 꺼졌던 경우, 예전에 받은 지문 등) 여기서 시작한다."""
    need(pid)
    st = boj.load(pid)
    spj.ensure(pid, st)
    return _spj_status(pid, st)


def _spj_status(pid, st):
    res = spj.status(pid, st)
    if res.get("checkerPath"):
        res["editorUri"] = workspace.editor_uri(Path(res["checkerPath"]))
    return res


@app.post("/api/problems/{pid}/spj")
def regenerate_spj(pid: int):
    """채점 방식을 다시 만든다 (있어도)."""
    need(pid)
    st = boj.load(pid)
    if not spj.enabled():
        raise HTTPException(400, ".env 의 SPJ=0 으로 꺼져 있습니다.")
    if not (spj.needed(st) or spj.stale(st)):
        raise HTTPException(400, "스페셜 저지 문제가 아닙니다.")
    spj.ensure(pid, st, force=True)
    return _spj_status(pid, st)


class Status(BaseModel):
    status: str
    reason: str | None = None


@app.post("/api/problems/{pid}/status")
def set_status(pid: int, body: Status):
    need(pid)
    try:
        return public(db.set_status(pid, body.status, body.reason))
    except ValueError as e:
        raise HTTPException(400, str(e)) from None


@app.delete("/api/problems/{pid}")
def remove(pid: int):
    need(pid)
    db.delete(pid)
    return {"ok": True}


class Lang(BaseModel):
    lang: str = "cpp"


@app.post("/api/problems/{pid}/start")
def start(pid: int, body: Lang):
    """현재 문제로 정하고, 풀이 파일을 (없으면 템플릿으로) 만들어 지문과 함께 VSCode 로 연다."""
    need(pid)
    lang = need_lang(body.lang)
    if boj.load(pid) is None:
        st = boj.fetch(pid)
        translate.ensure(pid, st)
        spj.ensure(pid, st)
    path = workspace.ensure_source(pid, lang)
    fields = {"language": lang}
    if need(pid)["presolved"] is None and env("BOJ_HANDLE"):
        try:                    # 예전에 푼 문제면 제출본 없이 하는 자동 AC 확인에서 뺀다 (watcher.recently_edited)
            fields["presolved"] = int(solvedac.solved_by(pid, env("BOJ_HANDLE")))
        except solvedac.ApiError:
            pass
    db.upsert(pid, **fields)
    p = db.set_status(pid, "current")
    return {"problem": public(p), "path": str(path), "opened": workspace.open_problem(pid, lang),
            "editorUri": workspace.editor_uri(path)}


@app.post("/api/problems/{pid}/open-editor")
def open_editor(pid: int, body: Lang):
    need(pid)
    lang = need_lang(body.lang)
    path = workspace.ensure_source(pid, lang)
    return {"path": str(path), "opened": workspace.open_problem(pid, lang), "editorUri": workspace.editor_uri(path)}


# ---- 제출 준비 ----

def _code(pid, lang):
    try:
        return workspace.read_source(pid, lang)
    except FileNotFoundError:
        raise HTTPException(400, f"풀이 파일({LANGS[lang]['file']})이 없습니다.") from None


class Judge(Lang):
    categories: list[str] | None = None      # 없으면 전부


@app.post("/api/problems/{pid}/judge")
@api_error
def run_judge(pid: int, body: Judge):
    """채점 진행을 NDJSON(한 줄에 이벤트 하나, judge.judge 참고)으로 흘려보낸다.
    풀이 파일이 없으면 스트림을 열기 전에 4xx 로 돌려준다."""
    need(pid)
    lang = need_lang(body.lang)
    if body.categories is not None and not set(body.categories) <= set(workspace.CATEGORIES):
        raise HTTPException(400, f"categories 는 {', '.join(workspace.CATEGORIES)} 중에서")
    st = boj.load(pid) or {}
    events = judge.judge(workspace.pdir(pid), _code(pid, lang), lang, boj.time_limit_ms(st), spj.mode(pid, st),
                         body.categories)

    def lines():
        try:
            for ev in events:
                yield json.dumps(ev, ensure_ascii=False) + "\n"
        except Exception as e:      # 스트림 도중에는 상태 코드를 바꿀 수 없으므로 이벤트로 알린다
            logging.getLogger("psweb").exception("채점 실패")
            yield json.dumps({"type": "error", "message": f"채점 중 오류: {e}"}, ensure_ascii=False) + "\n"
        finally:
            events.close()          # 브라우저가 끊어도 임시 폴더를 지운다

    return StreamingResponse(lines(), media_type="application/x-ndjson", headers={"Cache-Control": "no-cache"})


@app.post("/api/problems/{pid}/submit")
@api_error
def submit(pid: int, body: Lang):
    """지금의 풀이 파일을 제출본으로 떠 둔다. AC 가 확인되면 이 파일이 커밋된다."""
    need(pid)
    lang = need_lang(body.lang)
    code = _code(pid, lang)
    (workspace.pdir(pid) / f".submitted.{lang}").write_text(code, encoding="utf-8")
    # 이제부터 서버가 AC 를 확인한다 (브라우저를 닫거나 서버를 재시작해도 DB 에 남아 이어서 본다).
    db.upsert(pid, language=lang, submitted_at=db.now(), watch_until=db.now(watcher.WATCH_MINUTES))
    return {"code": code, "lines": len(code.splitlines()), "submitUrl": f"https://www.acmicpc.net/submit/{pid}"}


@app.get("/api/problems/{pid}/testgen")
def get_testgen(pid: int):
    """auto 테스트 생성 상태. 서버가 만드는 도중에 꺼졌으면 여기서 다시 시작한다."""
    need(pid)
    return testgen.status(pid, boj.load(pid))


@app.post("/api/problems/{pid}/testgen")
@api_error
def start_testgen(pid: int):
    """auto 테스트를 (다시) 만든다. 백그라운드로 하고, 검증을 통과했을 때만 기존 auto* 를 바꾼다."""
    need(pid)
    st = boj.load(pid)
    testgen.start(pid, st)
    return testgen.status(pid, st)


@app.post("/api/problems/{pid}/derive")
@api_error
def derive_test(pid: int, body: Lang):
    """지금 풀이가 틀리는 auto 테스트 중 가장 작은 것을 derived* 로 저장한다."""
    need(pid)
    lang = need_lang(body.lang)
    st = boj.load(pid) or {}
    return testgen.derive(pid, _code(pid, lang), lang, boj.time_limit_ms(st), spj.mode(pid, st))


@app.post("/api/problems/{pid}/check")
@api_error
def check(pid: int):
    """지금 바로 AC 를 확인한다 (서버도 제출 후 30초마다 확인한다)."""
    need(pid)
    res = watcher.confirm_ac(pid)
    return {**res, "problem": public(db.get(pid))}


@app.post("/api/problems/{pid}/mark-solved")
@api_error
def mark_solved(pid: int, body: Lang):
    """BOJ 에서 AC 를 직접 확인했을 때: solved.ac 확인 없이 AC 로 기록하고 커밋한다.

    BOJ 를 서버가 직접 확인할 수는 없다 (채점 현황은 robots.txt 에서 막혀 있고, 사용자 페이지는 로그인이 필요하다).
    제출본이 없으면 지금 코드를 커밋한다.
    """
    p = need(pid)
    lang = need_lang(body.lang)
    if not (workspace.pdir(pid) / f".submitted.{p['language']}").exists():
        db.upsert(pid, language=lang)        # 제출본이 없으면 화면에서 고른 언어의 지금 코드를 커밋한다
    res = watcher.confirm_ac(pid, manual=True)
    return {**res, "problem": public(db.get(pid))}


@app.post("/api/problems/{pid}/watch")
def watch(pid: int):
    """AC 확인을 (다시) 시작한다."""
    need(pid)
    return public(db.upsert(pid, watch_until=db.now(watcher.WATCH_MINUTES)))


@app.delete("/api/problems/{pid}/watch")
def unwatch(pid: int):
    need(pid)
    return public(db.upsert(pid, watch_until=None))


# ---- 개념 위키 (concepts/) ----

@app.get("/api/concepts")
@api_error
def concept_list():
    """클래스별 개념 목록과 문서의 한 줄 요약."""
    return concepts.overview()


@app.get("/api/concepts/{slug}")
@api_error
def concept_detail(slug: str):
    return concepts.detail(slug)


@app.post("/api/concepts/{slug}/open-editor")
@api_error
def concept_open_editor(slug: str):
    """문서를 VSCode 로 연다. 아직 없으면 VSCode 가 새 파일로 연다 (저장해야 생긴다)."""
    if not concepts.SLUG.match(slug):
        raise HTTPException(400, "잘못된 개념 이름입니다.")
    path = concepts.doc_path(slug)
    return {"path": str(path), "opened": workspace.open_in_editor(path), "editorUri": workspace.editor_uri(path)}


# ---- 예전 소스 모으기 ----

@app.get("/api/backfill/missing")
@api_error
def backfill_missing(refresh: bool = False):
    """푼 문제 중 solution/ 에 소스가 없는 것. solved.ac 목록은 캐시를 쓰고 refresh 때만 다시 받는다 (몇 초 걸린다)."""
    return backfill.missing(refresh)


@app.get("/api/backfill/next")
@api_error
def backfill_next(after: int = 0):
    """북마클릿: 다음으로 소스를 넣을 문제와 그 문제의 내 맞은 제출 (BOJ 채점 현황 주소)."""
    return {"next": backfill.next_missing(after)}


class Page(BaseModel):
    html: str
    confirm: bool = False
    hint: int | None = None     # 보던 문제 번호 (대회 중 제출이라 페이지에 번호가 없을 때만 쓴다)


@app.post("/api/backfill/parse")
@api_error
def backfill_parse(body: Page):
    """붙여넣은 BOJ 소스 페이지 해석 (저장하지 않는다)."""
    return backfill.parse_page(body.html, body.hint)


@app.post("/api/backfill/page")
@api_error
def backfill_page(body: Page):
    """북마클릿: BOJ 소스 페이지를 받아 바로 저장하고 다음 문제를 알려 준다."""
    if len(body.html) > 3_000_000:
        raise HTTPException(413, "페이지가 너무 큽니다.")
    return backfill.from_page(body.html, body.confirm, body.hint)


@app.get("/api/backfill/{pid}")
@api_error
def backfill_lookup(pid: int):
    return backfill.lookup(pid)


class Backfill(BaseModel):
    date: str
    lang: str
    code: str


@app.post("/api/backfill/{pid}")
@api_error
def backfill_add(pid: int, body: Backfill):
    return backfill.add(pid, body.date, body.lang, body.code)


# ---- 풀이 폴더 정리 ----

@app.get("/api/cleanup")
def cleanup_preview():
    """지금 정리하면 지워질 풀이 폴더 (AC 를 받고 마지막 제출일로부터 3일 이상 지난 것)."""
    return {"keepDays": cleanup.KEEP_DAYS, "candidates": cleanup.candidates()}


@app.post("/api/cleanup")
def cleanup_run():
    with watcher.commit_lock:
        return {"removed": cleanup.run()}


# ---- 프론트엔드 ----

@app.get("/{path:path}", include_in_schema=False)
def spa(path: str):
    if path.startswith("api/"):
        raise HTTPException(404)
    f = (CLIENT_DIST / path).resolve()
    if path and f.is_file() and CLIENT_DIST.resolve() in f.parents:
        return FileResponse(f)
    index = CLIENT_DIST / "index.html"
    if not index.exists():
        return JSONResponse({"detail": "프론트엔드가 빌드되지 않았습니다. ./setup.sh 를 실행하세요."}, status_code=503)
    # 해시가 붙은 assets/ 와 달리 index.html 은 늘 다시 확인하게 한다.
    # 빌드 후에도 예전 화면이 캐시에서 떠서 새 서버와 형식이 어긋나는 일을 막는다.
    return FileResponse(index, headers={"Cache-Control": "no-cache"})
