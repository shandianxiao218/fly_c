# Repository Guidelines

## 语言说明
- utf8
- 交互始终使用中文
- 代码注释使用中文
- 满足doxygen的格式注释

## 测试
- 使用CuTest
    
## Project Workflow (Large Tasks)

- 新规则：每完成一个小功能后自动执行 git 提交，无需额外确认。
- 新规则：软件需求、软件详细设计、软件开发计划文档需经用户确认方可修改。
- 新规则：完成待办清单中的任一事项后，必须同步更新 todo 文档、tracking 状态并立即提交一次 git 提交。

Create local Issues/PRs: for multi‑step work, add files under tracking/issues/ and tracking/prs/ to capture scope, owner, status, and validation notes. Prefer small, verifiable slices. Work the list sequentially: complete one issue/PR at a time. When marking one done, recommend the next issue to tackle in your final message. Stay on target: if we get sidetracked, return to the previously recommended next issue before ending the run. Periodic review: every few runs, list all open items in tracking/issues and tracking/prs, prune or update anything stale or superseded. Use repo tooling: validate each issue with  gcc
gcc build ./...,  gcc test ./..., and make health (or the quick status snippet) before marking complete. Lightweight Project Management (Agent Protocol)

Backlog structure: each issue in tracking/issues/ MUST include the header block below. PRs in tracking/prs/ SHOULD mirror it. Required (issues): Title, Status, Owner, Summary, Validation Recommended: Labels, Priority (P1–P3), DependsOn (IDs), Milestone Standard header (copy/paste): Title: <short> Status: New|In Progress|Done|Blocked Owner: <name> Labels: <comma-separated> Priority: P1|P2|P3 DependsOn: <IDs> Always track everything: any work started MUST have an issue. If you hit a bug you can’t resolve quickly, open a bug-labeled issue with repro, logs, and impact, and link it to the originating task. Working state: maintain tracking/status/overview.md with Current, Next, and Blocked. Update at the start and end of each run so recovery after interruptions is trivial. Outstanding work: when asked (or when helpful), surface a concise list of open issues ordered by DependsOn → Priority → Created, clearly marking the current Next item. Sequencing: when an issue depends on another, add DependsOn: to the issue file. The agent respects this order and will not start blocked work. Auto‑log blockers: if the agent cannot resolve something (missing access, flaky test, unclear requirement), create a blocking issue with context, attempts, logs/errors; mark the original as Blocked and link them. Resolve open issues/bugs: when asked, enumerate open issues first, confirm scope/priority, then execute from the top of the ordered list. Completion rules: only mark Done after build/tests pass and health checks succeed. Hygiene: periodically propose closing stale items and merging duplicates; upgrade Blocked to actionable by clarifying owners or details.

## MCP

Always use context7 when I need code generation, setup or configuration steps, or library/API documentation. This means you should automatically use the Context7 MCP tools to resolve library id and get library docs without me having to explicitly ask.

 
## Project Structure & Module Organization
The repository combines lightweight C tooling with navigation reference data. Keep production source in `src/` (create module folders such as `src/gps/` or `src/utils/` as needed) and companion headers in `include/`. Vendor test harness lives in `Cutest/`; treat it as read-only upstream code. `data/` holds small RINEX slices, SP3 ephemerides, and CSV trajectories used by simulations; update `data/README.md` whenever files change. Process artifacts remain in `tracking/` with issues under `tracking/issues/` and run state recorded in `tracking/status/overview.md`.

## Build, Test, and Development Commands
We rely on the system C toolchain. For quick builds run `mkdir -p build && gcc -I Cutest src/*.c Cutest/CuTest.c -o build/flyc`. Execute unit tests with `gcc -I Cutest tests/*_test.c Cutest/CuTest.c -o build/tests && build/tests`. Use `clang-format -i src/**/*.c include/**/*.h` before sending changes; configure per project `.clang-format` once introduced. If you add scripts, place them in `tools/` and update this section.

- Tools
  - Build helper tools: `make tools`
  - Validate exported CSV: `build/validate_viz_csv <path/to/viz.csv>` → prints `OK` on success, non-zero on error.
  - Generate API docs (requires doxygen): `make docs` → outputs to `docs/api/html/index.html` (will skip gracefully if doxygen is not installed)

## Coding Style & Naming Conventions
Use 4-space indentation and brace-on-next-line for functions. Keep identifiers lowercase_with_underscores, reserve ALL_CAPS for macros, and prefix static helpers with the module name (e.g., `nav_parse_epoch`). Document public functions with English Doxygen comments (`/** ... */`). Filenames stay lowercase with hyphens for docs and underscores for code.

## Testing Guidelines
Write CuTest suites in `tests/`, each file ending with `_test.c` and exposing `CuSuite*` factories. Group scenarios as `TestModule_Action` and prefer deterministic fixtures from `data/` or dedicated `tests/fixtures/`. Target baseline coverage for new logic; log the commands you ran and expected outputs in the linked issue. When failures depend on dataset changes, include the updated sample in `data/` and justify size increases.

## Commit & Pull Request Guidelines
- While git history is absent, align with the established prefixes: `[feat]`, `[fix]`, `[dev]`, `[cleanup]`. Summaries stay imperative (`[feat] add doppler smoothing kernel`) and reference issue IDs in the body. Pull requests should describe scope, list validation commands (e.g., `gcc ...`, `build/tests`), and attach relevant logs or screenshots. Ensure `tracking/status/overview.md` reflects the final Current/Next state before requesting review.

- Small, Atomic Changes.Prefer small, frequent commits that encompass a single logical change (e.g., one bug fix or one tiny feature). Each commit must be self-contained and leave the codebase in a working state. Therefore, always ensure all code compiles and tests pass before committing.

## Data & Reference Handling
Keep shared datasets minimal, anonymized, and clearly sourced; cite origin or licensing in `data/README.md`. Do not modify PDFs under `ICD/`; add replacement docs alongside and note the version. Large captures belong in external storage with a checksum recorded here.


- After each automatic commit, update tracking/status/overview.md with the completed work and the planned next step.

## 仓库规则补充（统一自 tracking/rules/）

### 提交规则（Testing Gate）
- 每次提交前，必须在本地完成构建并通过全部单元测试（CuTest）。
  - 构建命令：`gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc`
  - 测试命令：`gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests`
- 禁止提交会导致构建失败或测试不通过的变更（含临时占位代码）。
- 小步原子提交：每次提交后仓库应处于可构建、可测试、测试全绿的状态。
- 新增功能或修复缺陷时，必须同步补充/更新对应测试并确保通过。

### 沟通记录（节选）
- 2025-09-17：开始使用该模块，遵从用户指令开展工作。

### 新增管理规则
- 增加 md 文件前，必须得到我的允许。
