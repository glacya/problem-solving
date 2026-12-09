// 개념 문서 하나: concepts/<슬러그>.md 를 마크다운으로 그린다. [[슬러그]] 는 다른 문서로 가는 링크, $...$ 는 KaTeX.
import { useEffect, useMemo, useState } from "react";
import { Link, useNavigate, useParams } from "react-router";
import { api, openEditorResult, useConcept, useConcepts } from "../api";
import { ErrorBox } from "../components";
import { WikiHtml, WikiText, wikiHtml } from "../wikiMarkdown";

/** 클래스별로 접고 펼친다. 처음에는 보고 있는 문서의 클래스만 펼치고, 다른 클래스의 문서로 옮기면 그 클래스도 펼친다. */
function Sidebar({ current }: { current: string }) {
  const list = useConcepts();
  const classes = list.data?.classes ?? [];
  const currentLevel = classes.find((c) => c.concepts.some((x) => x.slug === current))?.level;
  const [open, setOpen] = useState<Set<number>>(new Set());
  useEffect(() => {
    if (currentLevel !== undefined) setOpen((o) => (o.has(currentLevel) ? o : new Set(o).add(currentLevel)));
  }, [currentLevel]);
  const toggle = (level: number) =>
    setOpen((o) => {
      const n = new Set(o);
      if (n.has(level)) n.delete(level);
      else n.add(level);
      return n;
    });

  return (
    <nav className="wiki-side card">
      <Link to="/concepts" className="small">
        ← 전체 목록
      </Link>
      {classes.map((c) => {
        const isOpen = open.has(c.level);
        return (
          <div key={c.level}>
            <button
              type="button"
              className={`wiki-side-class ${c.level === currentLevel ? "current" : ""}`}
              aria-expanded={isOpen}
              onClick={() => toggle(c.level)}
              title={c.title}
            >
              <span className="wiki-side-caret">{isOpen ? "▾" : "▸"}</span>
              클래스 {c.level}
              <span className="muted">{c.concepts.length}</span>
            </button>
            {isOpen && (
              <ul>
                {c.concepts.map((x) => (
                  <li key={x.slug}>
                    <Link
                      to={`/concepts/${x.slug}`}
                      className={`${x.slug === current ? "on" : ""} ${x.hasDoc ? "" : "missing"}`}
                    >
                      <WikiText text={x.name} />
                    </Link>
                  </li>
                ))}
              </ul>
            )}
          </div>
        );
      })}
    </nav>
  );
}

export default function ConceptPage() {
  const { slug = "" } = useParams();
  const doc = useConcept(slug);
  const navigate = useNavigate();
  const d = doc.data;
  const html = useMemo(() => (d?.markdown ? wikiHtml(d.markdown, d.names) : ""), [d]);

  // 중괄호로 감싼다: 최근 브라우저의 scrollTo 는 Promise 를 돌려주는데, 그대로 반환하면 React 가 정리 함수로 부르다 죽는다.
  useEffect(() => {
    window.scrollTo(0, 0);
  }, [slug]);

  const edit = async () => openEditorResult(await api.openConcept(slug));

  return (
    <div className="wiki-layout">
      <Sidebar current={slug} />
      <article className="card wiki-doc">
        {d && (
          <>
            <div className="wiki-head">
              <div>
                <div className="small muted">
                  <Link to="/concepts">개념</Link>
                  {d.level !== null && ` › 클래스 ${d.level}${d.classTitle ? ` · ${d.classTitle}` : ""}`}
                </div>
                <h1>
                  <WikiText text={d.name} />
                </h1>
              </div>
              <button className="btn" onClick={edit} title={d.path}>
                VSCode로 편집
              </button>
            </div>
            {d.markdown === null ? (
              <div className="wiki-empty">
                <p>아직 문서가 없습니다.</p>
                {d.scope && (
                  <p className="muted small">
                    목록에 적은 다룰 내용: <WikiText text={d.scope} />
                  </p>
                )}
              </div>
            ) : (
              <WikiHtml
                html={html}
                className="wiki-body"
                onClick={(e) => {
                  const a = (e.target as HTMLElement).closest("a[data-concept]");
                  if (a) {
                    e.preventDefault();
                    navigate(`/concepts/${a.getAttribute("data-concept")}`);
                  }
                }}
              />
            )}
            {d.backlinks.length > 0 && (
              <p className="small muted wiki-backlinks">
                이 개념을 언급하는 문서:{" "}
                {d.backlinks.map((b, i) => (
                  <span key={b.slug}>
                    {i > 0 && ", "}
                    <Link to={`/concepts/${b.slug}`}>
                      <WikiText text={b.name} />
                    </Link>
                  </span>
                ))}
              </p>
            )}
            <div className="wiki-pager">
              {d.prev ? <Link to={`/concepts/${d.prev.slug}`}>
                  ← <WikiText text={d.prev.name} />
                </Link> : <span />}
              {d.next ? <Link to={`/concepts/${d.next.slug}`}>
                  <WikiText text={d.next.name} /> →
                </Link> : <span />}
            </div>
          </>
        )}
        <ErrorBox error={doc.error} />
      </article>
    </div>
  );
}
