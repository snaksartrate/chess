# Chess Engine — Project Vision & Goals

> **North star:** Build a competitive chess engine from first principles, then develop the tooling, experiments, and evidence that make it a serious engineering project.

This is not a chess application with an engine attached. It is an independently engineered chess-playing system, with an application and research infrastructure built around it.

---

## 1. What success should look like

The project should earn three reactions:

- **Chess player:** “Wait, this thing actually plays?”
- **Computer science student:** “You implemented and optimized all of that?”
- **Engineer:** “This is a seriously engineered system.”

That requires more than a long feature list. The project must demonstrate:

1. **Playing strength** — it can compete against real opponents.
2. **Search efficiency** — it uses computation intelligently.
3. **Evaluation quality** — it recognizes more than material advantage.
4. **Experimental discipline** — improvements are measured, not assumed.
5. **Technical transparency** — its architecture and decisions can be explained.
6. **Practical usefulness** — people can actually use it to analyse chess.

## 2. Core goals

### Goal A — Build a genuinely competitive engine

Implement the chess engine's core independently:

- Position representation and game-state management.
- Legal move generation.
- Search algorithms.
- Position evaluation.
- Time management.
- UCI protocol support.

Develop the search progressively:

- Negamax and alpha-beta pruning.
- Iterative deepening.
- Move ordering.
- Transposition tables.
- Quiescence search.
- Principal Variation Search.
- Null-move pruning.
- Late Move Reductions.
- Other selective-search techniques where testing justifies them.

**Success measure:** playing strength established through controlled engine matches, not guessed from search depth or a handful of games.

Suggested ambition ladder (not guarantees):

| Stage | Target |
|---|---|
| Foundation | Plays complete, legal games reliably |
| Intermediate | Consistently defeats basic engines |
| Advanced | Challenges strong club-level players |
| Stretch | 2000+ estimated engine Elo |
| Moonshot | 2500+ estimated engine Elo |

Elo claims must always specify the time control, hardware, opponents, and testing conditions. These are aspirations, not promised outcomes.

### Goal B — Make it computationally efficient

The engine should not merely find good moves; it should search effectively.

Potential techniques to investigate:

- Bitboard-based board representation.
- Incremental evaluation.
- Zobrist hashing.
- Transposition tables.
- Efficient move ordering.
- Cache-conscious memory layout.
- Search pruning and reductions.

Benchmark each meaningful change.

| Experiment | Measurements |
|---|---|
| Move ordering | Nodes searched, search time, playing strength |
| Transposition tables | Hit rate, nodes saved, memory use |
| Bitboards | Move-generation speed |
| Pruning | Search reduction and playing strength |
| Incremental evaluation | Evaluation cost and NPS |

A useful result is not “this optimization is faster.” It is a reproducible finding such as:

> This change reduced node count on the benchmark suite while preserving playing strength within the uncertainty of the match results.

### Goal C — Develop a serious evaluation system

Move beyond material counting. Progressively investigate:

- Material balance.
- Piece-square tables.
- Mobility.
- Pawn structure.
- King safety.
- Passed pawns.
- Piece coordination.
- Space and control.
- Tactical threats.
- Endgame-specific evaluation.

Compare different evaluation approaches:

1. **Classical:** handcrafted positional features and scoring.
2. **Neural:** investigate NNUE-style evaluation.
3. **Hybrid:** combine handcrafted knowledge and learned evaluation.

Compare them under controlled conditions: playing strength, inference cost, memory use, and performance across different position types.

The purpose is not to add neural networks for appearance. It is to find out whether they provide a measurable benefit.

### Goal D — Build an automated improvement pipeline

Create infrastructure that can test candidate improvements with minimal manual intervention.

```text
Current engine
      |
Generate candidate change
      |
Build candidate
      |
Run correctness and regression tests
      |
Run candidate-vs-baseline matches
      |
Estimate strength difference and uncertainty
      |
  +---+---+
  |       |
Improved  Regressed
  |       |
Accept    Reject
  |       |
  +--- Repeat ---+
```

Potential extensions:

- Automated evaluation-parameter tuning.
- Search-parameter optimization.
- Self-play data generation.
- Opening-position diversity.
- Neural-network training, if pursued.
- Automatic regression detection.

**Important distinction:** this is an experimental engine-development pipeline. It does not imply that the engine autonomously discovers chess strategy.

### Goal E — Build rigorous testing infrastructure

Correctness must be demonstrated, not assumed.

| System | Purpose |
|---|---|
| Perft tests | Validate legal move generation |
| Differential testing | Compare behaviour with trusted implementations |
| Tactical test suites | Measure tactical capabilities |
| Position regression tests | Catch previously fixed failures |
| Self-play tournaments | Estimate playing strength |
| Performance benchmarks | Detect speed and memory regressions |
| Statistical analysis | Avoid misleading Elo conclusions |

Explicitly test:

- Castling and castling rights.
- En passant.
- Promotions.
- Check, checkmate, and stalemate.
- Repetition and move-count rules.
- Make/unmake move consistency.
- Zobrist hash consistency.
- Transposition-table correctness.

Testing should run automatically as part of the development workflow.

### Goal F — Build a useful analysis product

The engine should eventually be usable through a polished interface.

Possible capabilities:

- Live evaluation.
- Principal variation display.
- Multiple candidate moves.
- Search depth, nodes, and NPS.
- Position-evaluation breakdown.
- Mistake and blunder detection.
- Opening and endgame analysis.
- Engine-versus-engine analysis.

A particularly useful feature is **explainable evaluation**.

For a classical evaluation, show the contribution of features such as material, king safety, mobility, and pawn structure. Make clear that these are components of the engine's evaluation, not necessarily a complete explanation of its search decision.

---

## 3. University testing and competition

The university chess community is a practical testing opportunity.

Plan a **Human vs Engine Challenge**:

1. Invite strong university players.
2. Use consistent time controls and hardware.
3. Record games with participants' consent.
4. Analyse the games and identify recurring weaknesses.
5. Improve the engine.
6. Repeat the event after significant releases.

Also run engine-versus-engine matches. Human games are engaging demonstrations; engine matches provide a more controlled way to estimate playing strength.

Keep the two results distinct.

---

## 4. Priorities

Do not attempt every ambitious feature at once.

### Tier 1 — Essential foundation

- [ ] Complete engine built from first principles.
- [ ] Correct position representation and move generation.
- [ ] Strong search architecture.
- [ ] Classical evaluation.
- [ ] UCI compatibility.
- [ ] Automated correctness and regression tests.
- [ ] Reproducible performance and strength benchmarks.

### Tier 2 — Differentiation

- [ ] Advanced search optimizations.
- [ ] NNUE or hybrid evaluation experiments.
- [ ] Automated self-play tournaments.
- [ ] Parameter tuning.
- [ ] Explainable evaluation.
- [ ] Detailed performance research.

### Tier 3 — Moonshots

- [ ] Automated engine-improvement pipeline.
- [ ] Participation in external engine tournaments.
- [ ] University human-versus-engine event.
- [ ] Polished chess-analysis application.
- [ ] Technical report documenting architecture and experimental findings.

---

## 5. Definition of done

| Deliverable | Evidence of completion |
|---|---|
| Chess engine | Independently implemented engine that plays complete legal games |
| Playing strength | Reproducible match results and a documented rating estimate |
| Performance | Benchmarks for speed, memory, and search behaviour |
| Evaluation research | Controlled comparison of classical and experimental approaches |
| Improvement system | Automated self-play and candidate testing |
| Testing | Comprehensive correctness and regression suite |
| Interface | Usable analysis application |
| Competition | Documented human and engine match results |
| Documentation | Architecture, design decisions, experiments, and findings |

## 6. Engineering principles

These rules should guide implementation decisions:

1. **Do not implement a feature merely because Stockfish has it.**
2. Understand the problem each algorithm solves.
3. Measure its computational cost.
4. Test whether it improves playing strength or another defined metric.
5. Keep a baseline so improvements and regressions are visible.
6. Prefer a small, correct, measurable system over a large collection of poorly understood techniques.
7. Document experimental conditions so results can be reproduced.

For every major technique, answer:

- What problem does it solve?
- Why should it work?
- What does it cost?
- How will we measure its effect?
- What happens if we remove it?

---

## 7. Proposed architecture

```text
                 Chess Interface / UCI
                          |
                 Game State & Position
                          |
             +------------+------------+
             |                         |
       Move Generation            Evaluation
             |                         |
             +------------+------------+
                          |
                     Search Engine
          Negamax · Alpha-Beta · Pruning
             Iterative Deepening · PVS
                          |
              Best Move + Principal Variation


             Supporting Infrastructure
       +-------------+-------------------+
       |             |                   |
    Testing      Benchmarking       Experimentation
       |             |                   |
     Perft       Self-play          Parameter tuning
  Differential   Match suites       Evaluation research
  Regression     Performance        Candidate comparison
```

### Suggested implementation split

- **C++:** engine core, move generation, search, evaluation, UCI, performance-critical code.
- **Python:** tournament orchestration, experiment automation, statistical analysis, plots, and development tooling.

This is a starting proposal, not a restriction. Choose technologies based on the actual requirements of each subsystem.

---

## 8. Project narrative

The final project should be explainable in one technically defensible paragraph:

> We built a chess engine from first principles, developed and optimized its search and evaluation systems, established reproducible correctness and benchmarking infrastructure, and investigated methods for automatically improving its playing strength. We evaluated it through controlled engine matches and games against human players, documenting the architectural decisions, experiments, and results.

**The objective is not to claim that we built the world's strongest chess engine. It is to demonstrate that we can design, implement, measure, optimize, and experimentally improve a complex software system.**

---

## 9. Immediate next step

Before implementing algorithms, settle the engineering foundations:

1. Define requirements and non-goals.
2. Choose the board representation.
3. Design the position and move data structures.
4. Define module boundaries and interfaces.
5. Set up the build system, test framework, and benchmark harness.
6. Establish a baseline before optimizing anything.

**Build the measurement infrastructure early.** Otherwise, we will have no reliable way to tell whether the engine is actually getting better.
