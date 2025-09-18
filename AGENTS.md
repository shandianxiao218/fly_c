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

## Project Workflow (Large Tasks)

-   **Automated Commits**: Automatically perform a git commit after completing each small feature, without requiring extra confirmation.
-   **Document Change Control**: Modifications to high-level documents such as Software Requirements, Detailed Software Design, and the Software Development Plan must be confirmed by the user before being applied.
-   **Local Task Tracking**: For multi-step complex work, create files under `tracking/issues/` and `tracking/prs/` to capture scope, owner, status, and validation notes.
-   **Task Decomposition and Execution**:
    -   **Incremental Slices**: Prefer to break down work into small, verifiable slices.
    -   **Sequential Execution**: Work through the task list sequentially, completing one issue/PR at a time.
    -   **Stay on Target**: If sidetracked or interrupted, return to the previously recommended next issue before ending the run.
-   **Task Handoff**:
    -   When marking a task as done, recommend the next issue to tackle in your final message.
-   **Periodic Review**:
    -   Every few runs, review all open items in the `tracking/` directory. Prune, update, or merge anything stale or superseded.
-   **Completion Criteria**:
    -   Before marking an issue as complete, it must be validated by ensuring the code compiles successfully and all tests pass.

## Lightweight Project Management (Agent Protocol)

-   **Backlog Structure**:
    -   Each issue in `tracking/issues/` MUST include the standard header block. PRs in `tracking/prs/` SHOULD mirror it.
    -   **Standard Header (Copy/Paste)**:
        ```
        Title: <short>
        Status: New|In Progress|Done|Blocked
        Owner: <name>
        Labels: <comma-separated>
        Priority: P1|P2|P3
        DependsOn: <IDs>
        ```

-   **Track Everything**:
    -   Any work started MUST have a corresponding issue.
    -   If you encounter a bug that cannot be resolved quickly, open a new issue labeled as 'bug', document the reproduction steps, logs, and impact, and link it to the originating task.

-   **Working State**:
    -   Maintain the `Current`, `Next`, and `Blocked` status in the `tracking/status/overview.md` file.
    -   Update this file at the start and end of each run to make recovery from interruptions trivial.

-   **Reporting Outstanding Work**:
    -   When requested, provide a concise list of open issues.
    -   The list should be ordered by `DependsOn` → `Priority` → `Created`, and clearly mark the current 'Next' item.

-   **Sequencing**:
    -   When an issue depends on another, add a `DependsOn: <IDs>` field to its file.
    -   The workflow respects this order and will not start blocked work.

-   **Auto-log Blockers**:
    -   If the agent cannot resolve something (e.g., missing access, flaky test, unclear requirement), it should create a new blocking issue.
    -   This issue should include context, attempts made, and logs/errors. The original task should then be marked as 'Blocked' and linked to the new issue.

-   **Resolving Open Items**:
    -   When asked to work on open issues, first enumerate them, confirming the scope and priority.
    -   Then, execute from the top of the ordered list.

-   **Completion Rules**:
    -   Only mark an item as 'Done' after the build succeeds, all tests pass, and health checks are successful.

-   **Repository Hygiene**:
    -   Periodically propose closing stale items and merging duplicates.
    -   Upgrade 'Blocked' items to be actionable by clarifying owners or providing more details.

## MCP

Always use context7 when I need code generation, setup or configuration steps, or library/API documentation. This means you should automatically use the Context7 MCP tools to resolve library id and get library docs without me having to explicitly ask.

## Project Structure & Module Organization
The repository combines lightweight C tooling with navigation reference data. Keep production source in `src/` (create module folders such as `src/gps/` or `src/utils/` as needed) and companion headers in `include/`. Vendor test harness lives in `Cutest/`; treat it as read-only upstream code. `data/` holds small RINEX slices, SP3 ephemerides, and CSV trajectories used by simulations; update `data/README.md` whenever files change. Process artifacts remain in `tracking/` with issues under `tracking/issues/` and run state recorded in `tracking/status/overview.md`.

## Build, Test, and Development Commands
We rely on a standard C toolchain. **Build the project through the conventional compilation process and execute unit tests to verify code correctness**. Before committing, format the code using `clang-format -i src/**/*.c include/**/*.h` (if a `.clang-format` file is present in the project). If you add new scripts, place them in the `tools/` directory and update this section.

## Coding Style & Naming Conventions
Use 4-space indentation and brace-on-next-line for functions. Use `lowercase_with_underscores` for identifiers, reserve `ALL_CAPS` for macros, and prefix static helper functions with the module name (e.g., `nav_parse_epoch`). **All public functions must be documented using English Doxygen-style comments (`/** ... */`)**. Use lowercase with hyphens for documentation filenames and lowercase with underscores for code filenames.

## Testing Guidelines
Write CuTest suites in the `tests/` directory, with each test file ending in `_test.c` and exposing `CuSuite*` factory functions. Group test scenarios as `TestModule_Action` and prefer using deterministic fixtures from the `data/` directory or dedicated `tests/fixtures/`. Write baseline coverage tests for new logic; log the commands you ran and the expected outputs in the linked issue. When a test failure depends on a dataset change, include the updated sample in `data/` and justify the size increase.

## Commit & Pull Request Guidelines
-   While git history is absent, align with the established prefixes: `[feat]`, `[fix]`, `[dev]`, `[cleanup]`. Summaries stay imperative (`[feat] add doppler smoothing kernel`) and reference issue IDs in the body. Pull requests should describe scope, list validation commands (e.g., `gcc ...`, `build/tests`), and attach relevant logs or screenshots. Ensure `tracking/status/overview.md` reflects the final Current/Next state before requesting review.

-   Small, Atomic Changes. Prefer small, frequent commits that encompass a single logical change (e.g., one bug fix or one tiny feature). Each commit must be self-contained and leave the codebase in a working state. Therefore, always ensure all code compiles and tests pass before committing.

## Data & Reference Handling
Keep shared datasets minimal, anonymized, and clearly sourced; cite origin or licensing in `data/README.md`. Do not modify PDFs under `ICD/`; add replacement docs alongside and note the version. Large captures belong in external storage with a checksum recorded here.

-   After each automatic commit, update `tracking/status/overview.md` with the completed work and the planned next step.
-   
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
