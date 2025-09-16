# Repository Guidelines
## 语言说明
- utf8
- 交互始终使用中文
- 代码注释使用英语
- 满足doxygen的格式注释
  
## Project Workflow (Large Tasks)

Create local Issues/PRs: for multi‑step work, add files under tracking/issues/ and tracking/prs/ to capture scope, owner, status, and validation notes. Prefer small, verifiable slices. Work the list sequentially: complete one issue/PR at a time. When marking one done, recommend the next issue to tackle in your final message. Stay on target: if we get sidetracked, return to the previously recommended next issue before ending the run. Periodic review: every few runs, list all open items in tracking/issues and tracking/prs, prune or update anything stale or superseded. Use repo tooling: validate each issue with  build ./...,  test ./..., and make health (or the quick status snippet) before marking complete. Lightweight Project Management (Agent Protocol)

Backlog structure: each issue in tracking/issues/ MUST include the header block below. PRs in tracking/prs/ SHOULD mirror it. Required (issues): Title, Status, Owner, Summary, Validation Recommended: Labels, Priority (P1–P3), DependsOn (IDs), Milestone Standard header (copy/paste): Title: <short> Status: New|In Progress|Done|Blocked Owner: <name> Labels: <comma-separated> Priority: P1|P2|P3 DependsOn: <IDs> Always track everything: any work started MUST have an issue. If you hit a bug you can’t resolve quickly, open a bug-labeled issue with repro, logs, and impact, and link it to the originating task. Working state: maintain tracking/status/overview.md with Current, Next, and Blocked. Update at the start and end of each run so recovery after interruptions is trivial. Outstanding work: when asked (or when helpful), surface a concise list of open issues ordered by DependsOn → Priority → Created, clearly marking the current Next item. Sequencing: when an issue depends on another, add DependsOn: to the issue file. The agent respects this order and will not start blocked work. Auto‑log blockers: if the agent cannot resolve something (missing access, flaky test, unclear requirement), create a blocking issue with context, attempts, logs/errors; mark the original as Blocked and link them. Resolve open issues/bugs: when asked, enumerate open issues first, confirm scope/priority, then execute from the top of the ordered list. Completion rules: only mark Done after build/tests pass and health checks succeed. Hygiene: periodically propose closing stale items and merging duplicates; upgrade Blocked to actionable by clarifying owners or details.

## MCP

Always use context7 when I need code generation, setup or configuration steps, or library/API documentation. This means you should automatically use the Context7 MCP tools to resolve library id and get library docs without me having to explicitly ask.

## Git 提交规范
- 每完成一个小功能就进行提交
- `[feat]` - 新功能
- `[fix]` - Bug 修复
- `[dev]` - 开发中
- `[cleanup]` - 清理代码
  
## Project Structure & Module Organization
The repository currently hosts reference data for navigation experiments and team process trackers.
- data/ stores simulator fixtures such as sample_track.csv, RINEX navigation slices, and optional SP3 orbits; keep files tiny so builds stay quick.
- ICD/ collects specification PDFs (GPS/BeiDou); treat as read-only references.
- 	racking/issues/ captures per-task plans using the required header template; mirror progress in 	racking/status/overview.md, updating Current/Next/Blocked at the beginning and end of every session.

## Build, Test, and Development Commands
We rely on the Go toolchain even while the repository is mostly data.
- go build ./... ensures all packages compile; run from the repo root before you push or close an issue.
- go test ./... executes the full suite; extend with focused go test ./module/... when iterating quickly.
- Use make health (or the lightweight make quick-status) to surface lint, dependency checks, and other guardrails; extend the Makefile as new tooling lands.

## Coding Style & Naming Conventions
Format Go code with gofmt (tabs for indentation, camelCase identifiers, ALL_CAPS only for constants). Name packages with short lowercase nouns (	rack, orbit). Markdown and project docs use 80-100 character lines and sentence case headings. Data files remain CSV or ASCII; prefer lowercase filenames with hyphens.

## Testing Guidelines
Add unit tests alongside code using the _test.go suffix and descriptive TestFeature_Scenario names. Provide reproducible telemetry samples under 	estdata/ rather than reusing data/. Target >=80% coverage for new packages and record any manual verification notes in the linked issue. When adding CLI behavior, include golden-file tests and capture terminal output as evidence.

## Commit & Pull Request Guidelines
Follow the enforced prefixes: [feat], [fix], [dev], [cleanup]. Write imperative summaries ([feat] add inertial smoother). Reference the relevant issue ID in the body and list validation commands run. Pull requests should link their issue, outline scope, note data updates, and attach screenshots or logs for CLI output. Request review once go build/go test/make health succeed and tracking/status reflects the final state.

## Security & Data Handling
Avoid committing large confidential datasets; trim samples to the minimum needed for tests. Store credentials and API keys outside the repo, using environment variables or OS keychains. When sharing navigation files, document the source and licensing inside data/README.md before merging.
