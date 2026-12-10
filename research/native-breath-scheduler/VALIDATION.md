# Initial validation — 2026-12-10

Source commit: df9efacdd06499f12c958d265e774dddfabc1a41

Source blobs independently matched using git hash-object:
- breath_scheduler.hpp: 68d32dc72da4b32e4f3b6b9f3c987a9c5d409a68
- test_scheduler.cpp: 3332dd17c8e41d10ab441a75e8535e42d84b14d0

## x86_64 Linux, GCC 14.2.0

Optimized build: c++ -std=c++20 -O2 -Wall -Wextra -Werror test_scheduler.cpp -o test_scheduler

UBSan build: c++ -std=c++20 -O1 -g -fsanitize=undefined -fno-sanitize-recover=all test_scheduler.cpp -o test_scheduler_ubsan

Both executions passed all six scenario groups. Both printed:
```
SIMULATION citizens=8 starts=80 peak_in_flight=2 simulated_ms=10000 service_ms=100
PASS 6 scheduler scenarios
```

## ARM64 Linux, GCC 14.2.0

Optimized compilation succeeded. The isolated executor denied executing the generated temporary binary (PermissionError). The sandbox restriction was retained. ARM64 behavioral tests and sanitizer validation are therefore pending; no ARM64 runtime or real inference capacity claim is made.

## Limits

The simulation uses synthetic time and fixed 100 ms service. No actual LLM, parallel inference worker, world mutation, durable action deduplication, or restart recovery is tested. No current application integration or migration has been attempted.
