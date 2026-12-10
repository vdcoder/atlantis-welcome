# CTO prepares — next-stage foundation (2026-12-10)

Status: research branch; not a migration decision or production change.
Baseline: main at 07c8de8ac9835b88e0740d78ded63cb6906fcf72.

## What exists

- ASP.NET Core / .NET 10 API, EF Core and PostgreSQL persistence, Unity client.
- CitizenRuntime obtains a world snapshot, primes a cortex task where eligible,
  builds nearby entity and auditory observations, asks a registered controller
  for a CitizenBreath, validates citizen and observed revision, then executes
  cortex tool calls and embodied predictions.
- CitizenHostedService currently ticks every five seconds and invokes Orestes.
  Program.cs registers Orestes's controller; Predictor is a development stub
  (random embodied actions or a simulated cortex-task completion).
- CortexContext has static, dynamic, memory and echo areas; the current builder
  constructs new memory and echo areas for each breath. Do not infer durable
  cognitive continuity from those types alone.
- Existing cortex jobs, work orders, recorded prediction replay, economy,
  sponsorship and world persistence are assets to preserve and contract-test.
- The November 16 vision note establishes accountable relationships over time,
  verifiable behavior, boundaries and the distinction between continuity and
  claims of consciousness.

## Next-stage preparation

1. Characterize the existing API and replay contracts. Establish golden fixtures
   and a reproducible existing integration baseline before replacing components.
2. Prototype a portable native breath scheduler without changing existing code.
   Keep world mutation authoritative and separate from asynchronous inference.
   Bounded in-flight inference, one active breath per citizen, monotonic cadence,
   cancellation acknowledgement, generation IDs and observed revision metadata.
3. Introduce a model-independent cognition contract: immutable observation,
   citizen identity, breath ID, model/config version, proposed actions and
   validated outcomes. Revalidate effects against current authoritative world
   state and consent/authorization; do not reject all stale world revisions
   blindly or assume an old observation is permission to act.
4. Design durable citizen continuity: versioned memory, commitments and
   append-only observable outcome records. Recover interrupted work without
   replaying side effects. Protect private interactions; public accountability
   is not permission to publish private memory.
5. Benchmark real inference separately from scheduling. Proposed initial target:
   one-second breath cadence for eight citizens under a stated workload and
   hardware/model budget. Report per-citizen latency, missed cadence, fairness,
   queue depth, throughput and memory. Compare CPU/GPU inference separately.
6. Evaluate C++ and browser delivery in a vertical slice only after contracts and
   measurements are established. Preserve the current .NET/Unity application
   until a replacement meets agreed behavioral and performance gates.

## First executable preparation

See research/native-breath-scheduler. It is a dependency-free C++20 state
machine with synthetic-clock tests. No actual LLM, network, world mutation,
persistence, browser, worker threads or production integration is included.
A simulated eight-citizen cadence is a correctness illustration, not a measured
inference capacity claim. Tickets are process-local, not durable idempotency
keys. A timed-out worker holds its slot until acknowledged; real integration
must have an explicit policy for workers that never acknowledge.

No merge, deletion of existing components, external spend or live deployment
is part of this preparation. Architecture choices remain subject to measured
evidence and founder review.
