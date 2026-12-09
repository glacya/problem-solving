// 개념 위키 목록: concepts/index.md 의 클래스별 개념과 각 문서의 한 줄 요약. 검색어는 주소의 쿼리에 둔다.
import { useMemo } from "react";
import { Link, useSearchParams } from "react-router";
import { useConcepts } from "../api";
import { ErrorBox } from "../components";
import { WikiHtml, WikiText, wikiHtml } from "../wikiMarkdown";

const norm = (s: string) => s.toLowerCase().replace(/[\s\-–_'`]/g, "");

export default function Concepts() {
  const list = useConcepts();
  const [params, setParams] = useSearchParams();
  const q = params.get("q") ?? "";

  const classes = useMemo(() => {
    const k = norm(q);
    return (list.data?.classes ?? [])
      .map((c) => ({
        ...c,
        concepts: c.concepts.filter(
          (x) => !k || [x.name, x.slug, x.summary, x.scope].some((t) => norm(t).includes(k)),
        ),
      }))
      .filter((c) => !k || c.concepts.length);
  }, [list.data, q]);

  const all = list.data?.classes.flatMap((c) => c.concepts) ?? [];
  const written = all.filter((x) => x.hasDoc).length;

  return (
    <div className="stack">
      <section className="card">
        <div className="card-head">
          <h2>개념 위키</h2>
          {list.data && (
            <span className="muted small">
              개념 {all.length}개 · 문서 {written}개
            </span>
          )}
        </div>
        <p className="muted small">
          solved.ac 클래스 순서로 모은 알고리즘 개념입니다. 목록은 <code>concepts/index.md</code>, 문서는{" "}
          <code>concepts/&lt;슬러그&gt;.md</code> 에 있고, 문서 페이지의 'VSCode로 편집'으로 고칠 수 있습니다.
        </p>
        <div className="inline-form">
          <label className="field grow">
            찾기
            <input
              value={q}
              onChange={(e) => {
                const next = new URLSearchParams(params);
                if (e.target.value) next.set("q", e.target.value);
                else next.delete("q");
                setParams(next, { replace: true });
              }}
              placeholder="이름, 요약, 다룰 내용 (예: 이분, 오버플로, bfs)"
            />
          </label>
        </div>
        <ErrorBox error={list.error} />
      </section>

      {list.data && classes.length === 0 && <p className="muted">"{q}" 와 맞는 개념이 없습니다.</p>}
      {classes.map((c) => (
        <section key={c.level} className="card">
          <div className="card-head">
            <h2>
              클래스 {c.level}
              {c.title && <span className="muted wiki-class-title"> · {c.title}</span>}
            </h2>
          </div>
          <div className="wiki-grid">
            {c.concepts.map((x) => (
              <Link key={x.slug} to={`/concepts/${x.slug}`} className={`wiki-card ${x.hasDoc ? "" : "wiki-card-empty"}`}>
                <b>
                  <WikiText text={x.name} />
                </b>
                {x.hasDoc && x.summary ? (
                  <WikiHtml as="span" className="small muted" html={wikiHtml(x.summary, {}, true)} />
                ) : (
                  <span className="small muted">{x.hasDoc ? "요약 없음" : "아직 문서가 없습니다"}</span>
                )}
              </Link>
            ))}
          </div>
        </section>
      ))}
    </div>
  );
}
