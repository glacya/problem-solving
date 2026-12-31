// PS 서버(web/server/psweb/workspace.py)의 요청을 받아 파일을 정해진 그룹에 연다.
// `code` 명령에는 그룹을 고르는 옵션이 없어서 확장으로 한다.
//
// data/vscode/<pid>.sock 에서 한 줄짜리 JSON {"source", "statement"} 을 받고 {"ok": true} 로 답한다.
// 소켓 이름에 pid 를 넣어, 창을 새로고침할 때 이전 확장 호스트가 닫히면서 새 소켓을 지우지 않게 한다.
const fs = require("fs");
const net = require("net");
const path = require("path");
const vscode = require("vscode");

let server;

/** 이 창에 열린 PS 저장소. 없으면 undefined (다른 폴더의 창에서는 아무것도 하지 않는다). */
function findRoot() {
  return (vscode.workspace.workspaceFolders ?? [])
    .map((f) => f.uri.fsPath)
    .find((d) => fs.existsSync(path.join(d, "web/server/psweb/workspace.py")));
}

async function open(root, { source, statement }) {
  const problems = path.join(root, "problems") + path.sep;
  const show = (file, viewColumn, preserveFocus) => {
    if (!path.resolve(file).startsWith(problems)) throw new Error("problems/ 밖의 파일입니다");
    // vscode.open 은 사용자의 workbench.editorAssociations 를 따른다.
    return vscode.commands.executeCommand("vscode.open", vscode.Uri.file(file), {
      viewColumn, preserveFocus, preview: false,
    });
  };
  // 소스를 먼저 열어야 그룹이 하나뿐일 때 지문이 그 오른쪽에 새로 생긴다.
  await show(source, vscode.ViewColumn.One, false);
  if (statement) await show(statement, vscode.ViewColumn.Two, true);
}

function activate() {
  const root = findRoot();
  if (!root) return;
  const dir = path.join(root, "data", "vscode");
  fs.mkdirSync(dir, { recursive: true, mode: 0o700 });
  const sock = path.join(dir, `${process.pid}.sock`);
  fs.rmSync(sock, { force: true });

  server = net.createServer((conn) => {
    let buf = "";
    conn.setEncoding("utf8");
    conn.on("error", () => {});
    conn.on("data", async (chunk) => {
      buf += chunk;
      const end = buf.indexOf("\n");
      if (end < 0) return;
      const line = buf.slice(0, end);
      buf = "";
      let res = { ok: true };
      try {
        await open(root, JSON.parse(line));
      } catch (e) {
        res = { ok: false, error: String(e) };
      }
      conn.end(JSON.stringify(res) + "\n");
    });
  });
  server.on("error", (e) => console.error("ps-side-open:", e));
  server.listen(sock);
}

function deactivate() {
  server?.close();      // 소켓 파일도 지워진다
}

module.exports = { activate, deactivate };
