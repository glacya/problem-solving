// 개념 위키 마크다운: 코드(``` 블록, `인라인`)는 그대로 두고, 그 밖에서
// - $...$ / $$...$$ 수식은 마크다운이 건드리지 못하게 빼 두었다가 KaTeX 로 그린다.
// - [[슬러그]] 는 다른 문서로 가는 링크가 된다 (목록에 없는 슬러그는 회색 글자).
// - "1~20" 같은 범위 표기가 GFM 취소선(~...~)이 되지 않게 ~ 를 글자로 둔다.
import { useEffect, useRef } from "react";
import { marked } from "marked";
import renderMathInElement from "katex/contrib/auto-render";

const esc = (s: string) =>
  s.replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" })[c]!);

export function wikiHtml(md: string, names: Record<string, string>, inline = false) {
  const math: string[] = [];
  const body = md
    .split(/(```[\s\S]*?```|`[^`\n]*`)/g)
    .map((p, i) => {
      if (i % 2 === 1) return p; // 코드
      return p
        .replace(/\$\$[\s\S]+?\$\$|\$[^$\n]+?\$/g, (m) => `@@M${math.push(m) - 1}@@`)
        .replace(/~/g, "\\~")
        .replace(/\[\[([a-z0-9-]+)\]\]/g, (_, slug: string) => {
          const name = names[slug];
          if (!name) return `<span class="wiki-link missing" title="아직 개념 목록에 없습니다">${esc(slug)}</span>`;
          return `<a href="/concepts/${slug}" data-concept="${slug}" class="wiki-link">${esc(name)}</a>`;
        });
    })
    .join("");
  const html = (inline ? marked.parseInline(body, { async: false }) : marked.parse(body, { async: false, gfm: true })) as string;
  return html.replace(/@@M(\d+)@@/g, (_, k: string) => esc(math[Number(k)]));
}

/** 마크다운을 그린 HTML 에 KaTeX 를 입힌다. 문서는 저장소의 로컬 파일이라 신뢰하는 입력이다. */
export function WikiHtml({
  html,
  className,
  as: Tag = "div",
  onClick,
}: {
  html: string;
  className?: string;
  as?: "div" | "span";
  onClick?: React.MouseEventHandler;
}) {
  const ref = useRef<HTMLElement>(null);
  useEffect(() => {
    if (!ref.current) return;
    renderMathInElement(ref.current, {
      delimiters: [
        { left: "$$", right: "$$", display: true },
        { left: "$", right: "$", display: false },
      ],
      throwOnError: false,
    });
  }, [html]);
  return (
    <Tag
      ref={ref as React.Ref<HTMLDivElement & HTMLSpanElement>}
      className={className}
      onClick={onClick}
      dangerouslySetInnerHTML={{ __html: html }}
    />
  );
}

/** 개념 이름이나 다룰 내용 한 줄: $...$ 와 `코드` 가 있으면 그려 주고, 없으면 글자 그대로 둔다. */
export function WikiText({ text, className }: { text: string; className?: string }) {
  if (!/[$`]/.test(text)) return className ? <span className={className}>{text}</span> : <>{text}</>;
  return <WikiHtml as="span" className={className} html={wikiHtml(text, {}, true)} />;
}
