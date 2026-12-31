import { useEffect, useRef, useState, type ReactNode } from "react";
import { Link, useParams } from "react-router";
import { useMutation, useQuery, useQueryClient } from "@tanstack/react-query";
import {
  api,
  useDetail,
  useProblemMutation,
  useSettings,
  useSpj,
  useTestgen,
  type Category,
  type JudgeResult,
  type Lang,
  type Problem,
  type TestInfo,
  type TestResult,
} from "../api";
import { ErrorBox, LaterButton, StatusBadge, Tags, Tier, formatDate, formatDay } from "../components";

export default function SubmitPage() {
  const id = Number(useParams().id);
  const detail = useDetail(id);
  const settings = useSettings();
  const [lang, setLang] = useState<Lang | null>(null);
  const later = useProblemMutation((reason: string) => api.setStatus(id, "later", reason));

  useEffect(() => {
    if (detail.data && lang === null) {
      const { problem, langs } = detail.data;
      setLang(langs.includes(problem.language) ? problem.language : (langs[0] ?? problem.language));
    }
  }, [detail.data, lang]);

  if (detail.isPending || lang === null) return <p className="muted">불러오는 중...</p>;
  if (detail.error) return <ErrorBox error={detail.error} />;
  const p = detail.data.problem;
  const langs = detail.data.langs;

  return (
    <div className="stack">
      <section className="card">
        <div className="muted small">제출 준비</div>
        <h1>
          <Link to={`/problems/${id}`} className="plink">
            <span className="pid">{p.id}</span> {p.title}
          </Link>
        </h1>
        <div className="meta-line">
          <StatusBadge status={p.status} />
          <Tier level={p.level} />
          <Tags tags={p.tags} />
          <span className="muted small">
            {p.time_limit} · {p.memory_limit}
          </span>
          <span className="spacer" />
          {["current", "paused", "queued"].includes(p.status) && (
            <LaterButton busy={later.isPending} onSubmit={(r) => later.mutate(r)} />
          )}
        </div>
        {langs.length > 1 && (
          <div className="tabs">
            {(settings.data?.langs ?? []).filter((l) => langs.includes(l.id)).map((l) => (
              <button key={l.id} className={`tab ${lang === l.id ? "on" : ""}`} onClick={() => setLang(l.id)}>
                {l.label}
              </button>
            ))}
          </div>
        )}
        <ErrorBox error={later.error} />
      </section>
      {langs.length === 0 ? (
        <section className="card">
          <p className="muted">
            아직 풀이 파일이 없습니다. <Link to={`/problems/${id}`}>문제 페이지</Link>에서 언어를 골라 시작하세요.
          </p>
        </section>
      ) : (
        <Workbench p={p} lang={lang} tests={detail.data.tests} bojLang={settings.data?.langs.find((l) => l.id === lang)?.boj ?? lang} />
      )}
    </div>
  );
}

const CATEGORIES: { id: Category; label: string; empty: ReactNode }[] = [
  { id: "sample", label: "예제", empty: "예제가 없습니다." },
  { id: "auto", label: "무작위 생성", empty: "아직 생성하지 않았습니다." },
  { id: "derived", label: "오답 선별", empty: "무작위 테스트에서 틀린 것 중 가장 작은 것을 골라 저장합니다." },
  {
    id: "custom",
    label: "직접 생성",
    empty: (
      <>
        <code>inputs/이름.in</code> 과 <code>outputs/이름.out</code> 을 만들면 여기에 나옵니다.
      </>
    ),
  },
];

const isFail = (r: TestResult) => r.status !== "PASS" && r.status !== "SKIP";

/** 왼쪽은 테스트, 오른쪽(스크롤해도 따라온다)은 제출과 AC 확인. */
function Workbench({ p, lang, tests, bojLang }: { p: Problem; lang: Lang; tests: TestInfo[]; bojLang: string }) {
  const id = p.id;
  const judge = useJudge(id, lang);
  const gen = useTestgen(id);
  const qc = useQueryClient();
  const derive = useMutation({
    mutationFn: () => api.derive(id, lang),
    onSuccess: () => qc.invalidateQueries({ queryKey: ["problem", id] }),
  });
  // 서버가 AC 를 확인하는 동안 화면의 상태를 10초마다 다시 불러온다.
  // (확인 자체는 서버가 한다: 탭을 닫아도, 서버를 재시작해도 이어진다.) 같은 키라 위의 useDetail 캐시를 갱신한다.
  useQuery({ queryKey: ["problem", id], queryFn: () => api.detail(id), refetchInterval: p.watching ? 10_000 : false });

  // 무작위 테스트가 새로 만들어지면 목록을 다시 받고, 이름이 같은 예전 테스트의 결과는 지운다.
  const genStatus = gen.data?.status;
  const prevStatus = useRef(genStatus);
  useEffect(() => {
    if (prevStatus.current === "pending" && genStatus === "done") {
      judge.forget("auto");
      derive.reset();
      qc.invalidateQueries({ queryKey: ["problem", id] });
    }
    prevStatus.current = genStatus;
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [genStatus]);

  const { last, results } = judge;
  const known = new Set(tests.map((t) => t.name));
  const all = [...tests, ...(last?.tests ?? []).filter((t) => !known.has(t.name))];
  const waiting = judge.isPending ? (last?.tests ?? []).filter((t) => !results[t.name]).map((t) => t.name) : [];
  const shown = all.flatMap((t) => results[t.name] ?? []);
  const failed = shown.some(isFail) || (!!last && !last.compile.ok);

  return (
    <div className="with-aside">
      <section className="card">
        <div className="card-head">
          <h2>테스트</h2>
          <button className="btn btn-primary" onClick={() => judge.run(null)} disabled={judge.isPending || all.length === 0}>
            {!judge.isPending
              ? "전체 실행"
              : last
                ? `실행 중... (${last.results.length}/${last.tests.length})`
                : "컴파일 중..."}
          </button>
        </div>
        <p className="muted small">
          소스 코드를 컴파일해 <code>inputs/</code> 의 모든 입력을 테스트합니다.
        </p>
        <SpjInfo id={id} />
        <ErrorBox error={judge.error} />
        {last && !last.compile.ok && (
          <div className="error">
            <b>컴파일 에러</b>
            <pre className="log">{last.compile.log}</pre>
          </div>
        )}
        {last && shown.length > 0 && (
          <p className={`summary ${failed ? "bad" : judge.isPending ? "" : "good"}`}>
            <Counts results={shown} />
            {!judge.isPending && shown.length < all.length && ` · ${all.length - shown.length}개 미실행`} · 제한 {last.limitMs} ms
            {last.mode !== "exact" && ` · ${MODE_LABEL[last.mode]}`}
          </p>
        )}
        {CATEGORIES.map((c) => (
          <CategoryBox
            key={c.id}
            label={c.label}
            empty={c.empty}
            tests={all.filter((t) => t.category === c.id)}
            results={results}
            waiting={waiting}
            limitMs={last?.limitMs ?? 0}
            busy={judge.isPending}
            onRun={() => judge.run(c.id)}
            actions={
              c.id === "auto" ? (
                <GenerateButton id={id} onStart={() => derive.reset()} />
              ) : c.id === "derived" ? (
                <button
                  className="btn"
                  disabled={!gen.data?.autoCount || genStatus === "pending" || derive.isPending}
                  title={
                    gen.data?.autoCount
                      ? "지금 코드가 틀리는 무작위 테스트 중 가장 작은 것을 저장합니다"
                      : "무작위 테스트가 있어야 합니다"
                  }
                  onClick={() => derive.mutate()}
                >
                  {derive.isPending ? "찾는 중..." : "오답 테스트 선별"}
                </button>
              ) : null
            }
          >
            {c.id === "auto" && <GenerateInfo id={id} />}
            {c.id === "derived" && derive.data && (
              <div>
                {derive.data.name ? (
                  <>
                    <b>{derive.data.name}</b> 을 저장했습니다 ({derive.data.origin}
                    {derive.data.case ? ` 의 ${derive.data.case}번째 케이스` : ""}). 다시 누르면 그다음으로 작은 것을 찾습니다.
                  </>
                ) : (
                  derive.data.message
                )}
              </div>
            )}
            {c.id === "derived" && <ErrorBox error={derive.error} />}
          </CategoryBox>
        ))}
      </section>
      <aside className="aside stack">
        <SubmitCard id={id} lang={lang} bojLang={bojLang} failed={failed} />
        <AcCard p={p} lang={lang} />
      </aside>
    </div>
  );
}

function Counts({ results }: { results: TestResult[] }) {
  const fail = results.filter(isFail).length;
  const skip = results.filter((r) => r.status === "SKIP").length;
  return (
    <>
      {fail ? `${fail} failed, ` : ""}
      {results.length - fail - skip} passed{skip ? `, ${skip} skipped` : ""}
    </>
  );
}

/** 카테고리 하나: 개수와 결과 요약, 실행 버튼, 돌린 테스트 목록. */
function CategoryBox(props: {
  label: string;
  empty: ReactNode;
  tests: TestInfo[];
  results: Record<string, TestResult>;
  waiting: string[]; // 이번 실행에서 아직 끝나지 않은 테스트 (첫 번째가 실행 중)
  limitMs: number;
  busy: boolean;
  onRun: () => void;
  actions: ReactNode;
  children?: ReactNode;
}) {
  const { label, tests, results, waiting } = props;
  const done = tests.flatMap((t) => results[t.name] ?? []);
  const rows = tests.filter((t) => results[t.name] || waiting.includes(t.name));
  return (
    <div className="tcat small">
      <div className="tcat-head">
        <b>{label}</b>
        <span className="muted">{tests.length}개</span>
        {done.length > 0 && (
          <span className={done.some(isFail) ? "tcat-bad" : "tcat-good"}>
            <Counts results={done} />
          </span>
        )}
        <span className="spacer" />
        {props.actions}
        <button className="btn" disabled={props.busy || tests.length === 0} title={`${label} 테스트만 실행합니다`} onClick={props.onRun}>
          실행
        </button>
      </div>
      {tests.length === 0 && <div className="muted">{props.empty}</div>}
      {props.children}
      {rows.length > 0 && (
        <ul className="results">
          {rows.map((t) => {
            const r = results[t.name];
            return r ? (
              <ResultRow key={t.name} t={r} limitMs={props.limitMs} />
            ) : (
              <li key={t.name} className="result result-WAIT">
                <div className="result-head">
                  <span className="result-status">{t.name === waiting[0] ? "RUN" : "WAIT"}</span>
                  <span className="result-name">{t.name}</span>
                </div>
              </li>
            );
          })}
        </ul>
      )}
    </div>
  );
}

/** 무작위 테스트 생성/재생성. 힌트가 될 수 있는 것(테스트의 의도, 정답 코드)은 서버가 보내지 않는다. */
function GenerateButton({ id, onStart }: { id: number; onStart: () => void }) {
  const g = useTestgen(id).data;
  const qc = useQueryClient();
  const start = useMutation({
    mutationFn: () => api.startTestgen(id),
    onSuccess: (data) => {
      onStart();
      qc.setQueryData(["testgen", id], data);
    },
    onError: (e) => alert(e.message),
  });
  if (!g || g.status === "off") return null;
  const pending = g.status === "pending";
  const has = g.autoCount > 0;
  return (
    <button
      className="btn"
      disabled={pending || start.isPending}
      title="AI 가 힌트 없이 테스트를 만들고, 서버가 검증한 것만 저장합니다"
      onClick={() => {
        if (!has || confirm(`기존 무작위 테스트 ${g.autoCount}개를 새것으로 바꿀까요?\n새 테스트가 검증을 통과했을 때만 바꿉니다.`))
          start.mutate();
      }}
    >
      {pending ? "만드는 중..." : has ? "무작위 테스트 재생성" : "무작위 테스트 생성"}
    </button>
  );
}

function GenerateInfo({ id }: { id: number }) {
  const gen = useTestgen(id);
  const g = gen.data;
  if (!g) return <ErrorBox error={gen.error} />;
  return (
    <>
      {g.status === "pending" && <div className="muted">{g.stage}. 페이지를 닫아도 계속합니다.</div>}
      {g.status === "off" && <div className="muted">.env 의 TESTGEN=0 으로 꺼져 있습니다.</div>}
      {g.status === "error" && <div className="warn">만들지 못했습니다: {g.error}</div>}
      {g.status === "done" && g.autoCount > 0 && g.checks && (
        <details className="muted">
          <summary>서버가 확인한 것 {g.checks.length}개 (자동 생성이라 틀릴 수 있습니다)</summary>
          <ul>
            {g.checks.map((c, i) => (
              <li key={i}>{c}</li>
            ))}
          </ul>
        </details>
      )}
    </>
  );
}

function SubmitCard({ id, lang, bojLang, failed }: { id: number; lang: Lang; bojLang: string; failed: boolean }) {
  const submit = useProblemMutation(() => api.submit(id, lang));
  return (
    <section className="card">
      <div className="card-head">
        <h2>BOJ 에 제출</h2>
      </div>
      <button
        className="btn btn-primary btn-block"
        disabled={submit.isPending}
        onClick={() =>
          submit.mutate(undefined, {
            onSuccess: async (r) => {
              await navigator.clipboard.writeText(r.code).catch(() => {});
              window.open(r.submitUrl, "_blank", "noreferrer");
            },
          })
        }
      >
        코드 복사 · 제출 페이지 열기 ↗
      </button>
      <p className="muted small">
        지금의 소스를 제출본으로 저장하고 복사합니다. 언어는 <b>{bojLang}</b>를 고르세요.
        {failed && <span className="warn"> 테스트를 통과하지 못했습니다.</span>}
      </p>
      {submit.data && <p className="small">제출본을 저장했습니다 ({submit.data.lines}줄). AC 가 확인되면 커밋합니다.</p>}
      <ErrorBox error={submit.error} />
    </section>
  );
}

function AcCard({ p, lang }: { p: Problem; lang: Lang }) {
  const id = p.id;
  const check = useProblemMutation(() => api.check(id));
  const markSolved = useProblemMutation(() => api.markSolved(id, lang));
  const watch = useProblemMutation(() => api.watch(id));
  const unwatch = useProblemMutation(() => api.unwatch(id));
  return (
    <section className="card">
      <div className="card-head">
        <h2>AC 확인 · 커밋</h2>
      </div>
      {p.status === "solved" ? (
        <div className="ok-box">
          <b>AC</b> {formatDay(p.solved_at)} <Tier level={p.level} /> <Tags tags={p.tags} />
          {p.commit_log && <pre className="log">{p.commit_log}</pre>}
          {p.commit_log.startsWith("실패") && (
            <div className="actions">
              <button className="btn" onClick={() => check.mutate()} disabled={check.isPending}>
                {check.isPending ? "커밋하는 중…" : "다시 커밋"}
              </button>
              <span className="muted small">제출본이 없으면 지금 코드를 커밋합니다.</span>
            </div>
          )}
        </div>
      ) : (
        <>
          {p.watching && <p className="small warn">● 서버가 확인하는 중 ({formatDate(p.watch_until)} 까지)</p>}
          <div className="actions">
            <button className="btn" onClick={() => check.mutate()} disabled={check.isPending}>
              지금 확인
            </button>
            {p.watching ? (
              <button className="btn btn-ghost" onClick={() => unwatch.mutate()}>
                그만 확인
              </button>
            ) : (
              <button className="btn btn-ghost" onClick={() => watch.mutate()}>
                15분 동안 확인
              </button>
            )}
            <button
              className="btn"
              disabled={markSolved.isPending}
              title="solved.ac 확인 없이 AC 로 기록하고 커밋합니다"
              onClick={() => {
                const what = p.submitted_at ? "저장한 제출본" : "지금 코드 (제출본을 저장하지 않았습니다)";
                if (confirm(`BOJ 에서 AC 를 확인했나요?\n${what}을(를) solution/boj/ 에 커밋합니다.`)) markSolved.mutate();
              }}
            >
              직접 AC 처리
            </button>
          </div>
        </>
      )}
      {check.data && !check.data.solved && <p className="muted small">{check.data.message}</p>}
      <details className="muted small">
        <summary>상세 정보</summary>
        제출본을 저장하면 서버가 15분 동안 30초마다 solved.ac 를 확인하고, AC 가 보이면 제출본을 <code>solution/boj/</code> 에
        커밋합니다 (push 는 하지 않습니다). 제출본 없이 BOJ 에 바로 제출해도, 풀이 파일을 고친 뒤 3시간 동안은 2분마다 확인하고 지금
        코드를 커밋합니다. 브라우저를 닫거나 서버를 재시작해도 이어서 확인합니다. 이전에 푼 문제는 바로 AC 로 보입니다.
      </details>
      <ErrorBox error={check.error ?? watch.error ?? unwatch.error ?? markSolved.error} />
    </section>
  );
}

const MODE_LABEL = { exact: "보통 비교", float: "실수 오차 허용 비교", checker: "자동 생성 체커" } as const;

/** 스페셜 저지 문제의 로컬 채점 방식. 서버가 문제를 받을 때 백그라운드로 만든다 (그동안은 보통 비교). */
function SpjInfo({ id }: { id: number }) {
  const spj = useSpj(id);
  const qc = useQueryClient();
  const regen = useMutation({
    mutationFn: () => api.regenerateSpj(id),
    onSuccess: (data) => qc.setQueryData(["spj", id], data),
  });
  const s = spj.data;
  if (!s || s.status === "none") return null;

  const redo = (
    <button className="btn btn-ghost" disabled={regen.isPending || s.status === "pending"} onClick={() => regen.mutate()}>
      다시 만들기
    </button>
  );
  let body;
  if (s.status === "off") body = <>자동 체커가 꺼져 있어(<code>SPJ=0</code>) 보통 비교로 채점합니다.</>;
  else if (s.status === "pending") body = <>채점 방식을 만드는 중... 그동안은 보통 비교로 채점합니다.</>;
  else if (s.status === "error")
    body = (
      <>
        채점 방식을 만들지 못해 보통 비교로 채점합니다. {redo}
        <div className="muted">{s.error}</div>
      </>
    );
  else
    body = (
      <>
        {s.kind === "checker" ? (
          <>
            <b>자동 생성 체커</b>로 채점합니다 (
            <a href={s.editorUri} title={s.checkerPath}>
              checker.py
            </a>
            ).
          </>
        ) : s.kind === "float" ? (
          <>
            <b>실수 오차를 허용</b>해 채점합니다: 절대 {s.abs}
            {s.rel != null && <>, 상대 {s.rel}</>}.
          </>
        ) : s.kind === "unsupported" ? (
          <>로컬에서 판정할 수 없는 방식이라 보통 비교로 채점합니다 ({s.reason}).</>
        ) : (
          <>출력이 하나로 정해져 보통 비교로 채점합니다.</>
        )}{" "}
        {redo}
        {s.note && <div className="muted">근거: {s.note}</div>}
        {s.caution && <div className="muted">한계: {s.caution}</div>}
        {s.checks && s.checks.length > 0 && (
          <details className="muted">
            <summary>서버가 확인한 것 {s.checks.length}개</summary>
            <ul>
              {s.checks.map((c, i) => (
                <li key={i}>{c}</li>
              ))}
            </ul>
          </details>
        )}
        <div className="warn">자동으로 만든 채점 방식이라 틀릴 수 있습니다. 로컬 결과는 참고용이고, 최종 판정은 BOJ에서 확인하세요.</div>
      </>
    );
  return (
    <div className="spj small">
      <span className="badge">스페셜 저지</span> {body}
      <ErrorBox error={regen.error ?? spj.error} />
    </div>
  );
}

/** 테스트 실행. 서버가 테스트 하나를 끝낼 때마다 결과가 늘어난다.
 *  카테고리 하나만 돌리면 다른 카테고리의 이전 결과는 남기되, 그 사이 코드가 바뀌었으면 지운다.
 *  (결과는 화면에만 둔다. 출력 파일은 서버가 answers/ 에 남긴다.) */
function useJudge(id: number, lang: Lang) {
  const [last, setLast] = useState<JudgeResult | null>(null); // 마지막 실행
  const [results, setResults] = useState<Record<string, TestResult>>({}); // 이름 → 결과 (여러 번의 실행을 합친 것)
  const [error, setError] = useState<Error | null>(null);
  const [isPending, setPending] = useState(false);
  const ctrl = useRef<AbortController | null>(null);
  const category = useRef<Record<string, Category>>({});
  const hash = useRef<string | null>(null);

  // 언어를 바꾸거나 페이지를 떠나면 진행 중인 채점을 끊고 결과를 지운다.
  useEffect(() => {
    setLast(null);
    setResults({});
    setError(null);
    setPending(false);
    hash.current = null;
    return () => ctrl.current?.abort();
  }, [id, lang]);

  const without = (rs: Record<string, TestResult>, c: Category) =>
    Object.fromEntries(Object.entries(rs).filter(([name]) => category.current[name] !== c));
  const forget = (c: Category) => setResults((rs) => without(rs, c));

  /** null 이면 전체. */
  const run = (only: Category | null) => {
    ctrl.current?.abort();
    const c = new AbortController();
    ctrl.current = c;
    const kept = only ? without(results, only) : {};
    setLast(null);
    setResults(kept);
    setError(null);
    setPending(true);
    let base: Record<string, TestResult> | null = null;
    const onUpdate = (r: JudgeResult) => {
      if (c.signal.aborted) return;
      if (base === null) {
        base = r.codeHash === hash.current ? kept : {};
        hash.current = r.codeHash;
        for (const t of r.tests) category.current[t.name] = t.category;
      }
      setLast(r);
      setResults({ ...base, ...Object.fromEntries(r.results.map((t) => [t.name, t])) });
    };
    api
      .judge(id, lang, only && [only], onUpdate, c.signal)
      .catch((e: Error) => !c.signal.aborted && setError(e))
      .finally(() => ctrl.current === c && setPending(false));
  };
  return { last, results, error, isPending, run, forget };
}

function ResultRow({ t, limitMs }: { t: TestResult; limitMs: number }) {
  const failed = t.status !== "PASS" && t.status !== "SKIP";
  const [open, setOpen] = useState(failed);
  return (
    <li className={`result result-${t.status}`}>
      <button className="result-head" onClick={() => setOpen(!open)}>
        <span className="result-status">{t.status}</span>
        <span className="result-name">{t.name}</span>
        <span className="muted small">{t.reason || (t.status === "SKIP" ? "정답 없음 → answers/" + t.name + ".out" : "")}</span>
        <span className="spacer" />
        <span className={`small ${t.ms > limitMs ? "warn" : "muted"}`}>{t.ms} ms</span>
        <span className="muted small">{Math.round(t.memKb / 1024)} MB</span>
      </button>
      {open && (
        <div className="io">
          <div>
            <h4>입력</h4>
            <pre>{t.input}</pre>
          </div>
          {t.expected !== null && (
            <div>
              <h4>정답</h4>
              <pre>{t.expected}</pre>
            </div>
          )}
          <div>
            <h4>출력</h4>
            <pre>{t.output}</pre>
          </div>
          {t.stderr && (
            <div className="io-stderr">
              <h4>stderr</h4>
              <pre>{t.stderr}</pre>
              {t.stderrCut && (
                <p className="muted small">
                  앞부분만 표시했습니다 (전체 {t.stderrCut.size.toLocaleString()}바이트
                  {t.stderrCut.saved < t.stderrCut.size && `, 파일에는 앞 ${t.stderrCut.saved.toLocaleString()}바이트만 저장`}).{" "}
                  <a href={t.stderrCut.editorUri} title={t.stderrCut.path}>
                    VSCode로 열기: answers/{t.name}.err
                  </a>
                </p>
              )}
            </div>
          )}
        </div>
      )}
    </li>
  );
}
