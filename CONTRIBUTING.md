# Contributing

## Commit messages (Conventional Commits)
    <type>(<scope>): <imperative summary, max 72 chars>

    <why this change was needed; what it affects. Wrap at 72.>

    Refs: FR-0xx

Types: feat, fix, test, refactor, docs, build, ci, chore.
Example: `feat(domain): add Heading with [0, 360) validation`

Rules: one logical change per commit; tests in the same commit as the code;
every commit builds; no "wip" or "fix stuff".

## Pull requests
Branch from main, keep it small, CI must be green, squash-merge with a clean message.
