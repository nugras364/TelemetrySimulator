# Rules for AI coding agents (Antigravity, Claude, others)

Read this first. These rules override your defaults.

## Project
C++20 vehicle telemetry simulator. Requirements: docs/requirements (FR-/NFR- ids).
Layers: domain <- application <- infrastructure/presentation. Domain code never
depends on I/O, clocks, logging or the UI. Expected errors are returned
(`std::variant<T, Error>`), never thrown. Time is injected (ADR-0001).

## Workflow (every task)
1. One task = one branch (`feat/...`, `fix/...`, `docs/...`) = one pull request.
2. Write a failing test first, then the minimum code to pass it.
3. Run `./scripts/check.sh`. It must print `All checks passed.` before you commit.
   Never weaken a test, a warning flag or a clang-tidy rule to make it pass.
4. Commit small, using Conventional Commits (see CONTRIBUTING.md).
5. Open a PR using the template. Do not merge it yourself.

## Hard limits
- Never commit to `main`, force-push, rewrite history or delete branches.
- Never add secrets, tokens, keys or personal data. Never print environment variables.
- Never add a dependency or change CI permissions without asking. Pin by commit hash.
- Never disable sanitizers, `-Werror`, or clang-tidy.
- No `sleep` in tests. No raw `new`/`delete`. No `using namespace` in headers.
- Do not implement anything outside the current task, even if it looks useful.

## Code style
- Comments explain WHY (invariants, units, decisions), not what the line does.
- Every public type and function: one-line contract comment with units and ranges.
- Name units in identifiers or types (`metres`, `Deg`, `mps`).
- Mark getters and factories `[[nodiscard]]`.

## Reporting
End every task with: files changed, tests added, check.sh result, open questions.
