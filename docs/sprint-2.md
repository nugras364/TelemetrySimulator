# Sprint 2: identity, connection state and the telemetry reading

Goal: finish the validated value types and combine them into one `TelemetryReading`
that cannot hold bad data. You write the domain code. Antigravity may review it.
Every task = one branch = one PR = test first. Commits follow CONTRIBUTING.md.

Requirements touched: FR-001, FR-005, FR-007, FR-008. Details in the SRS.

## Design decisions (already made; challenge them in a PR comment if you disagree)
1. **Parse, don't validate.** Raw numbers from outside become validated types at the
   boundary. Inside the domain, a `Heading` is always a valid heading. A
   `TelemetryReading` is built only from already-valid parts, so it needs no checks of its own.
2. **Uniqueness is not a property of one `VehicleId`.** A value cannot know about other
   values. Uniqueness is enforced later by whatever registers vehicles (out of scope for v1.0,
   which has one vehicle). Record this in the ADR.
3. **VehicleId rules:** 1 to 64 characters, only `A-Z a-z 0-9 _ -`. Reason: ids end up in
   logs and file names; restricting characters blocks log injection (newlines, control codes).
4. **Raw connection values are untrusted.** A number arriving from a source must map to a
   defined `ConnectionStatus` or be rejected. Never `static_cast` an unchecked integer to an enum.
5. **Timestamps** use `std::chrono::system_clock::time_point` (UTC, ADR-0001). The
   "timestamp is in the future" rule needs a clock, so it belongs to the validator in Sprint 3,
   not to the value types.

## Task 0: repair Sprint 1 (about 45 min)
- `GeoPosition` stores `-0.0` for latitude, longitude and altitude. Normalize it, same as
  `Heading` and `Speed`. Tests first, one `signbit` assertion per field.
- Add boundary tests: `nextafter(90.0, 91.0)` rejected, +/-90 and +/-180 accepted.
- Move the `-kInf` case in `Speed.RejectsNegative` into `RejectsNonFinite`.
- Add `// Verifies: FR-xxx` above every existing test.
Commits: one per bullet. Branch: `fix/geoposition-negative-zero`.

## Task 1: VehicleId (FR-001)
Branch `feat/vehicle-id`.
- `enum class VehicleIdError : std::uint8_t { Empty, TooLong, InvalidCharacter }`
- `VehicleId::create(std::string_view)` returning `std::variant<VehicleId, VehicleIdError>`
- `const std::string& value() const noexcept`
- Tests to write first: "UGV-01" accepted; empty rejected; 64 characters accepted; 65 rejected;
  space, `/`, newline, `\0` and a UTF-8 character rejected; two ids with the same text compare equal
  (add `operator==` only when a test needs it).
- Think about: why take `string_view` but store `std::string`? What dangles if you store the view?
Reading: learncpp lessons 14.6, 14.9, 14.10 (access functions, constructors, initializer lists);
cppreference pages for `std::string_view` and `std::variant`.

## Task 2: ConnectionStatus (FR-005)
Branch `feat/connection-status`.
- `enum class ConnectionStatus : std::uint8_t { Disconnected, Connected }`
- `ConnectionStatus::fromRaw(int)` style free function returning
  `std::variant<ConnectionStatus, ConnectionStatusError>`; unknown values rejected.
- `toString(ConnectionStatus)` for logs. Tests: both values round-trip; `-1`, `2`, `255`,
  `INT_MAX` rejected; `toString` never returns an empty string.
- Think about: why does a `switch` over an enum class with no `default:` help the compiler help you?
Reading: learncpp 13.6 (scoped enums).

## Task 3: TelemetryReading (FR-007, FR-008)
Branch `feat/telemetry-reading`.
- Plain struct or small class holding: `VehicleId`, `GeoPosition`, `Speed`, `Heading`,
  `std::chrono::system_clock::time_point sourceTimestamp`.
- Constructor takes the validated types by value (move). There is no `create` and no error
  type, because nothing inside can be invalid.
- Tests: construct from valid parts and read each field back; copy keeps all fields equal;
  a `static_assert` that a `TelemetryReading` cannot be default-constructed.
- Write down in the PR: why is there no way to build one from raw doubles here?

## Task 4: requirements and ADR (docs only)
Branch `docs/srs-and-adr-0002`.
- `docs/requirements/software-requirements.md`: the FR and NFR tables from the plan, with a
  Status column (Planned / Implemented / Verified) and a Verified-by column naming tests.
- `docs/adr/0002-parse-dont-validate.md`: decisions 1 and 2 above, alternatives (validate
  inside every function; throw exceptions) and consequences.

## Definition of done for the sprint
- `./scripts/check.sh` prints `All checks passed.` and CI is green on Linux and Windows.
- Every test has a `// Verifies:` tag. Every FR touched shows Implemented or Verified in the SRS.
- You can explain every line, including why each `[[nodiscard]]` is there.
- Short retro in `docs/retro-sprint-2.md`: what was slow, what a test caught, what you'd change.
