// 백엔드(/api) 타입과 호출. 서버 상태는 TanStack Query 로 다룬다.
import { useMutation, useQuery, useQueryClient } from "@tanstack/react-query";

export type Status = "queued" | "current" | "paused" | "later" | "skipped" | "solved";
export type Lang = "cpp" | "py";

export interface Problem {
  id: number;
  title: string;
  status: Status;
  reason: string;
  source: string;
  language: Lang;
  time_limit: string;
  memory_limit: string;
  added_at: string;
  updated_at: string;
  started_at: string | null;
  submitted_at: string | null;
  solved_at: string | null; // 푼 날짜 YYYY-MM-DD (시각은 저장하지 않는다)
  level: number | null; // 푼 문제만 (안 푼 문제는 서버가 보내지 않는다)
  tags: string[] | null; // 푼 문제만
  watching: boolean; // 서버가 AC 를 확인하는 중
  watch_until: string | null;
  commit_log: string;
}

export interface Statement {
  title: string;
  timeLimit: string;
  memoryLimit: string;
  labels?: Label[]; // 예전에 받은 지문에는 없다
  sections: { key: string; name: string; html: string; text: string }[];
  samples: { input: string; output: string }[];
}

/** BOJ 가 제목 옆에 붙이는 라벨 (spj: 스페셜 저지, subtask: 서브태스크, ...) */
export interface Label {
  key: string;
  name: string;
}

/** 스페셜 저지 문제의 로컬 채점 방식 (서버가 백그라운드로 에이전트에게 만들게 한다). 자동 생성이라 틀릴 수 있다. */
export interface Spj {
  status: "none" | "off" | "pending" | "done" | "error"; // none: 스페셜 저지가 아님, off: .env 의 SPJ=0
  labels: Label[];
  kind?: "exact" | "float" | "checker" | "unsupported";
  abs?: number;
  rel?: number | null;
  note?: string; // 근거가 된 지문 문장
  caution?: string; // 체커가 놓칠 수 있는 점
  reason?: string; // unsupported 이유
  checks?: string[]; // 서버가 확인한 것
  checkerPath?: string;
  editorUri?: string;
  error?: string;
}

/** 영어·한국어가 아닌 지문의 한국어 번역 (서버가 백그라운드로 만든다). 예제는 번역하지 않는다. */
export interface Translation {
  status: "none" | "pending" | "done" | "error"; // none: 번역할 필요 없음
  lang?: string; // 원문 언어 ("러시아어")
  title?: string;
  sections?: Statement["sections"];
  error?: string;
}

/** 테스트 이름으로 서버가 정한다: sample*, auto*, derived*, 그 밖(custom). */
export type Category = "sample" | "auto" | "derived" | "custom";

export interface TestInfo {
  name: string;
  category: Category;
}

export interface Detail {
  problem: Problem;
  statement: Statement | null;
  tests: (TestInfo & { hasOutput: boolean })[]; // 실행 순서
  langs: Lang[];
  dir: string;
  editorUri: string;
}

export interface Settings {
  handle: string;
  hasKey: boolean;
  defaultQuery: string;
  langs: { id: Lang; label: string; boj: string }[];
  sourceLangs: { id: string; label: string }[]; // 예전 소스를 추가할 때 고르는 언어 (확장자)
}

/** 푼 문제 하나 (solved.ac 메타). 푼 문제라 티어와 태그가 있다. */
export interface SolvedMeta {
  id: number;
  title: string;
  level: number;
  tags: string[];
  solved_count: number | null;
}

export interface Missing {
  handle: string;
  solved: number; // 푼 문제 수
  local: number; // 그중 solution/ 에 소스가 있는 수
  fetchedAt: string; // solved.ac 에서 푼 문제 목록을 받은 시각 (서버 캐시)
  problems: SolvedMeta[]; // 소스가 없는 문제
}

/** 서버가 해석한 BOJ 소스 페이지. */
export interface BojPage {
  submissionId: number | null;
  user: string;
  problemId: number;
  problemTitle: string;
  result: string;
  accepted: boolean;
  language: string; // BOJ 표기 ("C++20")
  ext: string | null; // solution/ 확장자
  date: string; // 제출 날짜
  code: string;
  warnings: string[];
}

export interface BackfillInfo {
  id: number;
  title: string;
  solved: boolean;
  level: number | null; // 안 푼 문제는 서버가 보내지 않는다
  tags: string[] | null;
  files: string[]; // 이미 있는 solution 파일
  statusUrl: string | null; // BOJ 에서 내 AC 제출 보기 (브라우저로 직접 연다)
}

/** auto 테스트 자동 생성 상태. 서버가 백그라운드로 만들고, 검증을 통과했을 때만 기존 auto* 를 바꾼다. */
export interface Testgen {
  status: "none" | "off" | "pending" | "done" | "error"; // off: .env 의 TESTGEN=0
  autoCount: number; // 지금 있는 auto* 테스트 수
  stage?: string; // pending 일 때 진행 단계
  checks?: string[]; // 서버가 확인한 것
  error?: string;
}

/** 오답 선별: 틀리는 auto 테스트 중 가장 작은 것을 저장한 결과. */
export interface Derived {
  name: string | null; // 저장한 이름 (derived1). 없으면 message
  origin?: string;
  case?: number | null; // 한 파일에 케이스가 여럿이면 몇 번째였는지
  message?: string;
}

export interface TestResult {
  name: string;
  status: "PASS" | "WA" | "RE" | "TLE" | "SKIP" | "CHK"; // CHK: 스페셜 저지 체커가 죽음 (정답 여부 모름)
  ms: number;
  memKb: number;
  reason: string;
  input: string;
  expected: string | null;
  output: string;
  stderr: string; // 앞부분만
  stderrCut?: { size: number; saved: number; path: string; editorUri: string } | null; // 잘렸을 때만
}

export interface JudgeResult {
  lang: Lang;
  limitMs: number;
  mode: "exact" | "float" | "checker"; // 이번 채점에 쓴 비교 방식
  compile: { ok: boolean; ms: number; log: string };
  codeHash: string; // 돌린 코드. 다른 카테고리의 이전 결과가 같은 코드의 것인지 본다
  tests: TestInfo[]; // 돌릴 테스트 (실행 순서)
  results: TestResult[]; // 끝난 것만, tests 순서대로 늘어난다
  done: boolean;
}

/** /judge 가 NDJSON 으로 한 줄씩 보내는 채점 진행 이벤트 */
type JudgeEvent =
  | ({ type: "compile" } & Omit<JudgeResult, "results" | "done">)
  | ({ type: "result" } & TestResult)
  | { type: "done" }
  | { type: "error"; message: string };

/** 채점을 시작하고, 이벤트가 올 때마다 지금까지의 결과로 onUpdate 를 부른다. */
async function judgeStream(
  id: number,
  lang: Lang,
  categories: Category[] | null, // null 이면 전부
  onUpdate: (r: JudgeResult) => void,
  signal?: AbortSignal,
) {
  const res = await fetch(`/api/problems/${id}/judge`, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ lang, categories }),
    signal,
  });
  if (!res.ok || !res.body) {
    const data = await res.json().catch(() => ({}));
    throw new ApiError(typeof data.detail === "string" ? data.detail : `HTTP ${res.status}`);
  }
  if (!(res.headers.get("Content-Type") ?? "").includes("ndjson"))
    // 화면과 서버의 빌드가 어긋난 경우 (예전 서버가 JSON 하나로 답함)
    throw new ApiError("서버가 예전 형식으로 답했습니다. ./setup.sh 로 빌드하고 ./ps.sh restart 후 새로고침하세요.");
  let cur: JudgeResult | null = null;
  const handle = (line: string) => {
    if (!line.trim()) return;
    const ev = JSON.parse(line) as JudgeEvent;
    if (ev.type === "error") throw new ApiError(ev.message);
    if (ev.type === "compile") {
      const { type: _, ...rest } = ev;
      cur = { ...rest, results: [], done: false };
    } else if (!cur) {
      return;
    } else if (ev.type === "result") {
      const { type: _, ...t } = ev;
      cur = { ...cur, results: [...cur.results, t] };
    } else {
      cur = { ...cur, done: true };
    }
    onUpdate(cur);
  };
  const reader = res.body.pipeThrough(new TextDecoderStream()).getReader();
  let buf = "";
  for (;;) {
    const { value, done } = await reader.read();
    if (done) break;
    buf += value;
    const lines = buf.split("\n");
    buf = lines.pop() ?? "";
    lines.forEach(handle);
  }
  handle(buf);
  if (!cur || !(cur as JudgeResult).done) throw new ApiError("채점이 중간에 끊겼습니다.");
}

/** 개념 위키: concepts/index.md 의 개념 하나. summary 는 문서의 한 줄 요약 (문서가 없으면 ""). */
export interface ConceptItem {
  slug: string;
  name: string;
  scope: string; // 목록에 적은 "다룰 내용"
  hasDoc: boolean;
  summary: string;
}

export interface ConceptList {
  classes: { level: number; title: string; concepts: ConceptItem[] }[];
}

export interface ConceptRef {
  slug: string;
  name: string;
}

export interface ConceptDoc {
  slug: string;
  name: string;
  level: number | null; // 목록에 없는 문서면 null
  classTitle: string;
  scope: string;
  markdown: string | null; // 문서가 아직 없으면 null
  path: string;
  names: Record<string, string>; // 슬러그 → 이름 ([[슬러그]] 링크 표시용)
  backlinks: ConceptRef[];
  prev: ConceptRef | null;
  next: ConceptRef | null;
}

export class ApiError extends Error {}

async function call<T>(path: string, init?: { method?: string; body?: unknown }): Promise<T> {
  const res = await fetch(`/api${path}`, {
    method: init?.method ?? (init?.body === undefined ? "GET" : "POST"),
    headers: { "Content-Type": "application/json" },
    body: init?.body === undefined ? undefined : JSON.stringify(init.body),
  });
  const data = await res.json().catch(() => ({}));
  if (!res.ok) throw new ApiError(typeof data.detail === "string" ? data.detail : `HTTP ${res.status}`);
  return data as T;
}

export const api = {
  settings: () => call<Settings>("/settings"),
  problems: () => call<Problem[]>("/problems"),
  detail: (id: number) => call<Detail>(`/problems/${id}`),
  translation: (id: number) => call<Translation>(`/problems/${id}/translation`),
  retranslate: (id: number) => call<Translation>(`/problems/${id}/translate`, { body: {} }),
  spj: (id: number) => call<Spj>(`/problems/${id}/spj`),
  regenerateSpj: (id: number) => call<Spj>(`/problems/${id}/spj`, { body: {} }),
  draw: (n: number, query?: string) =>
    call<{ query: string; added: Problem[]; failed: { id: number; error: string }[] }>("/draw", { body: { n, query } }),
  add: (id: number) => call<Problem>("/problems", { body: { id } }),
  setStatus: (id: number, status: Status, reason?: string) =>
    call<Problem>(`/problems/${id}/status`, { body: { status, reason } }),
  remove: (id: number) => call<{ ok: boolean }>(`/problems/${id}`, { method: "DELETE", body: {} }),
  start: (id: number, lang: Lang) =>
    call<{ problem: Problem; opened: boolean; editorUri: string; path: string }>(`/problems/${id}/start`, { body: { lang } }),
  openEditor: (id: number, lang: Lang) =>
    call<{ opened: boolean; editorUri: string; path: string }>(`/problems/${id}/open-editor`, { body: { lang } }),
  judge: judgeStream,
  submit: (id: number, lang: Lang) => call<{ code: string; lines: number; submitUrl: string }>(`/problems/${id}/submit`, { body: { lang } }),
  testgen: (id: number) => call<Testgen>(`/problems/${id}/testgen`),
  startTestgen: (id: number) => call<Testgen>(`/problems/${id}/testgen`, { body: {} }),
  derive: (id: number, lang: Lang) => call<Derived>(`/problems/${id}/derive`, { body: { lang } }),
  check: (id: number) =>
    call<{ solved: boolean; message?: string; problem: Problem; commit?: { ok: boolean; log: string } }>(
      `/problems/${id}/check`,
      { body: {} },
    ),
  markSolved: (id: number, lang: Lang) =>
    call<{ solved: boolean; problem: Problem; commit?: { ok: boolean; log: string } }>(`/problems/${id}/mark-solved`, {
      body: { lang },
    }),
  watch: (id: number) => call<Problem>(`/problems/${id}/watch`, { body: {} }),
  unwatch: (id: number) => call<Problem>(`/problems/${id}/watch`, { method: "DELETE", body: {} }),
  health: () => call<{ ok: boolean }>("/health"),
  sync: () =>
    call<{ solved: { id: number; title: string; solvedAt: string; hasSource: boolean }[] }>("/sync", { body: {} }),
  missing: (refresh = false) => call<Missing>(`/backfill/missing${refresh ? "?refresh=true" : ""}`),
  parsePage: (html: string, hint?: number) => call<BojPage>("/backfill/parse", { body: { html, hint: hint ?? null } }),
  backfillInfo: (id: number) => call<BackfillInfo>(`/backfill/${id}`),
  backfill: (id: number, date: string, lang: string, code: string) =>
    call<{ id: number; path: string; history: string; historyFiles: string[] }>(`/backfill/${id}`, {
      body: { date, lang, code },
    }),
  concepts: () => call<ConceptList>("/concepts"),
  concept: (slug: string) => call<ConceptDoc>(`/concepts/${encodeURIComponent(slug)}`),
  openConcept: (slug: string) =>
    call<{ opened: boolean; editorUri: string; path: string }>(`/concepts/${encodeURIComponent(slug)}/open-editor`, {
      body: {},
    }),
  cleanupPreview: () =>
    call<{ keepDays: number; candidates: { id: number; title: string; last: string }[] }>("/cleanup"),
  cleanup: () => call<{ removed: { id: number; title: string; last: string }[] }>("/cleanup", { body: {} }),
};

/** 서버 연결 상태. 끊기면 5초마다 다시 확인한다. */
export const useHealth = () =>
  useQuery({
    queryKey: ["health"],
    queryFn: api.health,
    retry: false,
    refetchInterval: (q) => (q.state.status === "error" ? 5_000 : 30_000),
    refetchIntervalInBackground: true,
  });

export const useSettings = () => useQuery({ queryKey: ["settings"], queryFn: api.settings, staleTime: 60_000 });
export const useProblems = () => useQuery({ queryKey: ["problems"], queryFn: api.problems });
export const useDetail = (id: number) => useQuery({ queryKey: ["problem", id], queryFn: () => api.detail(id) });

/** 번역 중이면 3초마다 다시 받는다. */
export const useTranslation = (id: number) =>
  useQuery({
    queryKey: ["translation", id],
    queryFn: () => api.translation(id),
    refetchInterval: (q) => (q.state.data?.status === "pending" ? 3000 : false),
  });

/** 스페셜 저지 채점 방식. 만드는 중이면 3초마다 다시 받는다. */
export const useSpj = (id: number) =>
  useQuery({
    queryKey: ["spj", id],
    queryFn: () => api.spj(id),
    refetchInterval: (q) => (q.state.data?.status === "pending" ? 3000 : false),
  });

/** auto 테스트 생성 상태. 만드는 중이면 3초마다 다시 받는다. */
export const useTestgen = (id: number) =>
  useQuery({
    queryKey: ["testgen", id],
    queryFn: () => api.testgen(id),
    refetchInterval: (q) => (q.state.data?.status === "pending" ? 3000 : false),
  });

/** 소스가 없는 푼 문제. 서버가 solved.ac 목록을 캐시하므로 빠르다 (처음 한 번과 '새로 불러오기' 때만 몇 초).
 *  북마클릿이 다른 탭에서 저장하므로 창으로 돌아오면 다시 받는다. */
export const useMissing = () =>
  useQuery({ queryKey: ["backfill-missing"], queryFn: () => api.missing(), retry: false });

/** 개념 위키. 문서는 VSCode 에서 고치므로 창으로 돌아오면 다시 받는다 (기본 refetchOnWindowFocus). */
export const useConcepts = () => useQuery({ queryKey: ["concepts"], queryFn: api.concepts });
export const useConcept = (slug: string) =>
  useQuery({ queryKey: ["concept", slug], queryFn: () => api.concept(slug), retry: false });

/** BOJ 채점 현황: 그 문제의 내 맞은 제출. */
export const statusUrl = (id: number, handle: string) =>
  `https://www.acmicpc.net/status?problem_id=${id}&user_id=${encodeURIComponent(handle)}&result_id=4`;

/** 문제 상태를 바꾸는 요청 뒤에 목록과 상세를 다시 불러온다. */
export function useProblemMutation<A, R>(fn: (a: A) => Promise<R>) {
  const qc = useQueryClient();
  return useMutation({
    mutationFn: fn,
    onSuccess: () => {
      qc.invalidateQueries({ queryKey: ["problems"] });
      qc.invalidateQueries({ queryKey: ["problem"] });
    },
  });
}

/** VSCode 로 열기: 서버가 직접 열지 못하면 vscode:// 링크로 연다. */
export function openEditorResult(r: { opened: boolean; editorUri: string }) {
  if (!r.opened) window.location.href = r.editorUri;
}
