# Vehicle telemetry simulator

C++20 simulator and monitor for one uncrewed ground vehicle. Synthetic data only.

## Develop (no local install)
Open the repository in GitHub Codespaces (Code > Codespaces), then:

    ./scripts/check.sh

Quick loop while coding:

    cmake --preset dev && cmake --build --preset dev && ctest --preset dev

## Quality gates
Warnings are errors, AddressSanitizer and UBSan, clang-tidy, clang-format,
CI on Linux and Windows, dependencies pinned by commit.

## Rules
No employer or school code, data or credentials in this repository.

See `docs/sprint-1.md` for current work.
