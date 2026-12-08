# Appointment Studio

Browser-based appointment demo with localStorage persistence and 30-minute slots. The original JavaScript implementation remains the UI and persistence layer.

## Portable C++ booking core

A header-only C++11 interval calendar is available in `cpp/include/appointment_core.hpp`. It validates same-day minute ranges, rejects overlapping half-open intervals, bounds storage at compile time, and supports cancellation. It intentionally does not implement dates, time zones, identity, persistence, notifications or multi-user locking; those remain application/backend responsibilities.

Build and test:
```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
npm test
```

The C++ core is suitable for host-side scheduling logic and constrained embedded controllers, not a replacement for the browser's durable booking service. Use a trusted server clock and transactional storage before production deployment.
