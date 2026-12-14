# ADR-0001: Time sources and error reporting

Status: accepted

## Time
- Freshness (age of telemetry) is measured with `std::chrono::steady_clock`, taken
  when a reading is received. The wall clock can jump (NTP sync, manual change),
  which would make fresh data look stale or stale data look fresh.
- `std::chrono::system_clock` (UTC) is used for log entries and for the timestamp
  the source puts on a reading.
- Both are injected, so tests never sleep.

## Errors
- Expected failures (bad input) are return values, not exceptions.
- `std::expected` is C++23 and this project is C++20, so we use `std::variant`.

## Consequence
The clock interface in the original plan exposed a single `now()`. It needs two
clocks, or two interfaces.
