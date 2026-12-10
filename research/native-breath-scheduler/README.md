# Native breath scheduler research

C++20, no third-party dependencies. Single-owner deterministic scheduling
state machine. Worker execution and authoritative action validation belong
outside this component.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Or compile directly with a C++20 compiler:
```sh
c++ -std=c++20 -O2 -Wall -Wextra -Werror test_scheduler.cpp -o /tmp/breath_scheduler_tests
/tmp/breath_scheduler_tests
```

The tests cover capacity, fairness, duplicate completion, late completion,
timeout acknowledgement, cadence without queued catchup breaths, invalid
inputs and a synthetic eight-citizen simulation. They are not model inference
benchmarks. See ../../docs/architecture/next-stage-preparation.md for scope.
