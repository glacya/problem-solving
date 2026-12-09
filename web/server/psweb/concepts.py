"""개념 위키: concepts/index.md(클래스별 개념 목록)와 concepts/<슬러그>.md(문서)를 읽는다.

목록과 문서는 사용자가 직접 고치고 커밋하는 파일이다. 서버는 읽기만 하고, 편집은 VSCode로 연다.
목록 형식: "## 클래스 N: 제목" 아래 "- `슬러그` 이름 — 다룰 내용". "클래스"로 시작하지 않는 절(나중에 넣을 것 등)은 위키에 싣지 않는다.
문서의 한 줄 요약은 본문의 첫 "> " 줄이다.
"""
import re

from .config import CONCEPTS

INDEX = CONCEPTS / "index.md"
SLUG = re.compile(r"^[a-z0-9]+(?:-[a-z0-9]+)*$")
_SECTION = re.compile(r"^##\s+클래스\s*(\d+)\s*(?::\s*(.*))?$")
_ITEM = re.compile(r"^-\s+`([a-z0-9-]+)`\s+(.+?)(?:\s+—\s+(.*))?$")
_LINK = re.compile(r"\[\[([a-z0-9-]+)\]\]")


class ConceptError(Exception):
    def __init__(self, status, message):
        super().__init__(message)
        self.status = status


def doc_path(slug):
    return CONCEPTS / f"{slug}.md"


def _read_doc(slug):
    p = doc_path(slug)
    return p.read_text(encoding="utf-8") if p.is_file() else None


def _summary(md):
    for line in (md or "").splitlines():
        if line.startswith(">"):
            return line.lstrip("> ").strip()
    return ""


def load_index():
    """[{level, title, concepts: [{slug, name, scope}]}]. 같은 슬러그가 두 번 나오면 처음 것만 쓴다."""
    if not INDEX.is_file():
        return []
    classes, cur, seen = [], None, set()
    for line in INDEX.read_text(encoding="utf-8").splitlines():
        if line.startswith("## "):
            m = _SECTION.match(line.strip())
            cur = {"level": int(m.group(1)), "title": (m.group(2) or "").strip(), "concepts": []} if m else None
            if cur:
                classes.append(cur)
            continue
        if cur is None:
            continue
        m = _ITEM.match(line.strip())
        if m and m.group(1) not in seen:
            seen.add(m.group(1))
            cur["concepts"].append({"slug": m.group(1), "name": m.group(2).strip(), "scope": (m.group(3) or "").strip()})
    return classes


def overview():
    classes = load_index()
    for c in classes:
        for x in c["concepts"]:
            md = _read_doc(x["slug"])
            x["hasDoc"] = md is not None
            x["summary"] = _summary(md)
    return {"classes": classes}


def detail(slug):
    if not SLUG.match(slug):
        raise ConceptError(400, "잘못된 개념 이름입니다.")
    classes = load_index()
    flat = [(c, x) for c in classes for x in c["concepts"]]
    names = {x["slug"]: x["name"] for _, x in flat}
    hit = next(((c, x) for c, x in flat if x["slug"] == slug), None)
    md = _read_doc(slug)
    if hit is None and md is None:
        raise ConceptError(404, f"'{slug}' 는 개념 목록에도, 문서에도 없습니다.")
    # 이 문서를 링크하는 다른 문서
    backlinks = []
    for _, x in flat:
        if x["slug"] != slug and f"[[{slug}]]" in (_read_doc(x["slug"]) or ""):
            backlinks.append({"slug": x["slug"], "name": x["name"]})
    i = next((k for k, (_, x) in enumerate(flat) if x["slug"] == slug), None)
    nav = lambda k: {"slug": flat[k][1]["slug"], "name": flat[k][1]["name"]} if i is not None and 0 <= k < len(flat) else None  # noqa: E731
    return {
        "slug": slug,
        "name": hit[1]["name"] if hit else slug,
        "level": hit[0]["level"] if hit else None,
        "classTitle": hit[0]["title"] if hit else "",
        "scope": hit[1]["scope"] if hit else "",
        "markdown": md,
        "path": str(doc_path(slug)),
        "names": names,  # [[슬러그]] 링크를 이름으로 보여 주려고
        "backlinks": backlinks,
        "prev": nav(i - 1) if i is not None else None,
        "next": nav(i + 1) if i is not None else None,
    }


def links(md):
    return _LINK.findall(md or "")
