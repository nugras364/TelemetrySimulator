# Software Requirements Specification (SRS)

We will use a simplified IEEE-style Software Requirements Specification structure.

Each requirement gets a unique identifier so that we can trace it through implementation, testing and release.

## Status & Priority Legends

- **Priority:** `MUST` = required for v1.0 · `SHOULD` = desirable · `COULD` = optional
- **Status:** `Planned` = not yet implemented · `Implemented` = code/config exists, pending full verification · `Verified` = implemented and verified by automated tests or CI

## 3.1 Functional requirements

Functional requirements describe what the system must do.

| ID | Requirement | Priority | Status | Verified-by |
| --- | --- | --- | --- | --- |
| FR-001 | The system shall initialize a vehicle instance with a unique vehicle identifier. | MUST | Planned | — |
| FR-002 | The system shall maintain latitude, longitude and altitude as position information. | MUST | Verified | `GeoPosition.KeepsValidValues`, `GeoPosition.AcceptsExactBoundaries` |
| FR-003 | The system shall maintain vehicle speed. | MUST | Verified | `Speed.KeepsValidValue`, `Speed.AcceptsZero`, `Speed.StoresNegativeZeroAsPositiveZero` |
| FR-004 | The system shall maintain vehicle heading in degrees. | MUST | Verified | `Heading.KeepsValidValue`, `Heading.AcceptsBoundaries`, `Heading.StoresNegativeZeroAsPositiveZero` |
| FR-005 | The system shall maintain connection status. | MUST | Planned | — |
| FR-006 | The system shall generate telemetry readings at a configurable interval. | MUST | Planned | — |
| FR-007 | Each telemetry reading shall contain a timestamp. | MUST | Planned | — |
| FR-008 | The system shall validate incoming telemetry before accepting it. | MUST | Planned | — |
| FR-009 | The system shall reject invalid position coordinates. | MUST | Verified | `GeoPosition.RejectsOutOfRangeLatitude`, `GeoPosition.RejectsOutOfRangeLongitude`, `GeoPosition.RejectsNonFiniteValues` |
| FR-010 | The system shall reject negative speed values. | MUST | Verified | `Speed.RejectsNegative`, `Speed.RejectsNonFinite` |
| FR-011 | The system shall validate heading within the range [0, 360). | MUST | Verified | `Heading.AcceptsBoundaries`, `Heading.RejectsOutOfRangeValues`, `Heading.RejectsNonFiniteValues` |
| FR-012 | The system shall identify stale telemetry based on a configurable threshold. | MUST | Planned | — |
| FR-013 | The system shall detect simulated disconnections. | MUST | Planned | — |
| FR-014 | The system shall detect simulated reconnections. | MUST | Planned | — |
| FR-015 | The system shall record significant system events. | MUST | Planned | — |
| FR-016 | The system shall record error messages with timestamps. | MUST | Planned | — |
| FR-017 | The system shall display the latest accepted vehicle state. | MUST | Planned | — |
| FR-018 | The system shall display telemetry freshness and connection status. | MUST | Planned | — |
| FR-019 | The system shall allow the simulation to be started and stopped. | MUST | Planned | — |
| FR-020 | The system shall allow the telemetry interval to be configured. | SHOULD | Planned | — |
| FR-021 | The system shall allow the stale-data threshold to be configured. | MUST | Planned | — |
| FR-022 | The system shall support a deterministic simulation mode for automated testing. | MUST | Planned | — |
| FR-023 | The system shall display a history of recent events. | SHOULD | Planned | — |
| FR-024 | The system shall save application logs to a file. | MUST | Planned | — |

## 3.2 Data validation requirements

This is especially important because vehicle data is safety-relevant, even though our initial system is only a simulator.

| Data | Validation rule |
| --- | --- |
| Latitude | Between -90 and +90 degrees |
| Longitude | Between -180 and +180 degrees |
| Altitude | Finite numeric value; unit is metres |
| Speed | Finite value greater than or equal to zero; metres/second |
| Heading | Finite value from 0 inclusive to 360 exclusive |
| Timestamp | Valid timestamp; future timestamps handled explicitly |
| Vehicle ID | Non-empty and unique |
| Connection state | Must match a defined connection-state enumeration |

Additional design decisions:
- Use `double` for geographic coordinates and speed.
- Do not accept `NaN` or infinity.
- Do not silently convert invalid input into valid data.
- A rejected telemetry message must not overwrite the last accepted vehicle state.
- A disconnected vehicle can retain its last known state, but that state must not be presented as fresh.

For this simulator, altitude is a relative or simulated value, not a certified geographic altitude measurement.

## 3.3 Non-functional requirements

Non-functional requirements define how well the system must operate.

| ID | Category | Requirement | Proposed acceptance measure | Status | Verified-by |
| --- | --- | --- | --- | --- | --- |
| NFR-001 | Performance | Telemetry processing shall be efficient. | Process 100 simulated readings/second in the test environment | Planned | — |
| NFR-002 | Reliability | Invalid telemetry shall not crash the application. | All invalid-input tests pass | Planned | — |
| NFR-003 | Maintainability | Components shall have clearly defined responsibilities. | No UI or simulator dependencies in domain logic | Verified | `CMakeLists.txt` (`vts_domain` target), `AGENTS.md` |
| NFR-004 | Portability | The software shall support Windows and Linux. | Successful builds on both CI environments | Verified | `.github/workflows/ci.yml` (`linux`, `windows` jobs) |
| NFR-005 | Testability | Core logic shall support deterministic testing. | Tests do not depend on wall-clock sleeps | Implemented | `tests/unit/*Test.cpp` (no sleeps; deterministic mode `FR-022` planned) |
| NFR-006 | Usability | Status information shall be understandable. | Operator can distinguish fresh, stale and disconnected | Planned | — |
| NFR-007 | Scalability | The architecture shall support future multiple telemetry sources. | Alternative source can implement the interface | Planned | — |
| NFR-008 | Observability | Important events shall be logged. | Logs contain timestamp, severity and message | Planned | — |
| NFR-009 | Reproducibility | Builds shall use controlled dependencies. | Clean checkout builds with documented commands | Verified | `CMakeLists.txt` (pinned GoogleTest SHA), `CMakePresets.json`, `scripts/check.sh` |
| NFR-010 | Security | External input shall be validated. | Invalid input cannot corrupt application state | Planned | — |
| NFR-011 | Documentation | All public interfaces and installation steps shall be documented. | Documentation checklist completed | Planned | — |
| NFR-012 | Portability | Time handling shall not rely on local timezone assumptions. | Store timestamps consistently in UTC | Planned | — (UTC decided in ADR-0001) |
| NFR-013 | Resource management | Resources shall have clear ownership. | RAII and standard C++ resource management | Verified | `.clang-tidy`, `scripts/check.sh` (`dev` ASan/UBSan + `tidy`) |
| NFR-014 | Compatibility | The project shall compile using the documented C++ standard. | C++20 enabled and verified in CI | Verified | `CMakeLists.txt` (`CMAKE_CXX_STANDARD 20`), `.github/workflows/ci.yml` |

These performance figures are initial project targets, not measured results. We will benchmark the implementation before claiming they are achieved.
