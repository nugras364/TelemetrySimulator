# Sprint 1: validated domain types

Work on a branch, open a pull request, merge only when CI is green.

## Task 0: read the worked example (30-45 min)
Read `GeoPosition.hpp`, `GeoPosition.cpp` and its test. Answer in the PR description:
1. Why is the constructor private?
2. Why is finiteness checked before range?
3. What does `[[nodiscard]]` prevent?

Read: learncpp.com 14.6 (access functions), 14.8 (encapsulation), 14.9 (constructors),
14.10 (member initializer list), 13.6 (scoped enums).

## Task 1: Heading (you write it)
- Valid range is [0, 360) degrees.
- Accept 0 and 359.999; reject 360, -0.001, NaN and infinity, with distinct errors.
- Write one failing test first, make it pass, then add the next.

Read: GoogleTest Primer (assertions, simple tests).

## Task 2: Speed (you write it)
- Metres per second, finite, zero or greater.
- Decide what -0.0 should do, and record the decision in a test.

## Done when
- `./scripts/check.sh` passes and CI is green on Linux and Windows.
- You can explain every line you added.
