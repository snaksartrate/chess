# Chess Engine — Practical Complexity

> An experimental chess engine designed to make objectively sound chess practically difficult for human opponents.

## 1. The Idea

Most chess engines aim to find the objectively strongest move.

This project explores a different question:

**When multiple moves are sufficiently close in objective strength, can an engine deliberately choose the one that creates the greatest practical difficulty for its human opponent?**

Consider two candidate moves:

- Move A is objectively best, but leads to a relatively straightforward continuation.
- Move B is nearly as good, but creates a complicated position with multiple threats, tactical possibilities, and difficult defensive decisions.

A conventional engine may prefer Move A.

Our engine aims to investigate when Move B is the more dangerous practical choice.

The objective is not to play randomly, sacrifice material recklessly, or manufacture complications for their own sake. It is to create meaningful difficulties while preserving acceptable objective chess quality.

The intended result is an engine that makes its opponents calculate, question their decisions, and work hard to defend their positions.

---

## 2. Core Philosophy

### Objective Strength

The engine must remain objectively sound.

Complications are useful only when their practical benefit justifies their objective cost.

We distinguish between:

- **Sound complexity:** Difficult positions that preserve acceptable objective evaluations.
- **Unsound complexity:** Complications that make the engine's position objectively worse.
- **Artificial complexity:** Extra calculation without meaningful practical pressure.

The engine must not prefer an inferior (relative to eval=zero, not relative to the position from the best move) position simply because it is difficult to understand.

### Practical Difficulty

The engine should investigate positions that demand substantial calculation and accurate decisions from human opponents.

Potential characteristics include:

- Multiple serious candidate moves.
- Tactical threats and combinations.
- Difficult defensive choices.
- Positional and tactical sacrifices.
- Simultaneous threats.
- Complicated continuations in which inaccurate decisions can have significant consequences.

The number of legal moves alone is not a sufficient measure of complexity. The quality of the alternatives and the difficulty of the resulting continuation matter.

### One General Playing Style

The engine will have one general playing style.

It will not maintain separate personalities or individually trained versions for different opponents.

The goal is to develop a consistent playing philosophy rather than an opponent-specific adaptation system. (It could be explored as a part of the future scope, though)

### Computational Efficiency

The project aims to extract as much playing strength as possible from a limited amount of search work.

The preferred direction is to maximize playing strength per node searched, rather than simply maximizing nodes per second or search depth.

---

## 3. Playing Modes

The current requirements describe two modes.

### Optimal Play

Select moves according to the engine's objective search and evaluation.

### Dr Crazy Play

Investigate practical-complexity-based move selection while preserving objective quality. (Yeah, the name needs to be changed and upgraded.)

The proposed direction is:

1. Evaluate candidate moves objectively.
2. Discard moves that are clearly inferior.
3. Identify the remaining objectively acceptable candidates.
4. Evaluate the practical complexity of their continuations.
5. Select a move using objective quality and practical difficulty.

The acceptable evaluation-loss window and complexity-ranking algorithm remain research questions.

These modes describe the intended behaviour. They are not claims of completed functionality.

---

## 4. Technical Direction

The project is investigating several interconnected areas.

| Area | Purpose |
|---|---|
| Position Representation | Represent the board, side to move, special move rights, counters, and relevant history. |
| Legal Move Generation | Generate moves that comply with chess rules. |
| Search | Explore possible continuations efficiently. |
| Evaluation | Estimate the objective quality of a position. |
| Move Ordering | Improve search efficiency by prioritising promising moves. |
| Transposition Tables | Reuse information from previously searched positions. |
| Neural Networks | Investigate learned position evaluation and practical-complexity estimation. |
| Complexity Analysis | Investigate how difficult a continuation is for a human opponent. |

The current vision considers neural-network-based evaluation.

Candidate information includes piece attack relationships, hanging and defended pieces, tactical sequences, multiple threats, and king exposure.

These are candidate features, not a finalized network architecture.

The project will distinguish between:

- Search: exploring continuations.
- Evaluation: estimating objective position quality.
- Practical-complexity analysis: estimating human-facing difficulty.
- Move selection: deciding which objectively acceptable move best serves the chosen playing mode.

The exact interaction between these components remains subject to research and experimentation.

---

## 5. Development Philosophy

The project follows a staged engineering process:

1. Vision
2. Requirements
3. Research
4. Architecture
5. Decomposition
6. Scheduling
7. Validation

The intention is to understand the underlying problems and compare alternatives before committing to an architecture.

The initial implementation milestone is a mechanically correct baseline:

- Construct positions from valid FEN input.
- Generate legal moves.
- Search continuations.
- Return legal moves.
- Detect terminal positions.
- Handle invalid input correctly.

This baseline is not expected to play strong chess initially.

Subsequent work will focus on objective evaluation, practical-complexity analysis, and systematic improvement.

Playing strength and practical difficulty will be measured separately. Engine-versus-engine matches can help assess objective strength, but human-facing experiments will ultimately be necessary to establish whether the intended playing style actually makes the engine harder to face.

---

## 6. Current Status

**Early development — vision and requirements documented; research and implementation in progress.**

This repository preserves the initial project snapshot, including exploratory code and supporting project documentation.

The project is not yet a completed or tournament-ready chess engine.

Proposed algorithms, research hypotheses, and future capabilities should not be interpreted as implemented features.

---

## 7. Project Documentation

The accompanying text documents preserve the project's planning and research.

They distinguish between:

- Established requirements.
- Technical research and findings.
- Proposed approaches.
- Unresolved questions.
- Decisions that have not yet been made.

These documents are intended to evolve alongside the implementation without losing the reasoning behind important engineering decisions.

---

## 8. Historical Note — Independent Project Conception

This project was conceived and development began before Chess.com introduced its **Tricky** move classification.

The development chronology is as follows:

| Date | Event |
|---|---|
| 10 December 2026 | Fedora setup completed during the night. |
| 11 December 2026 | Work on the chess engine project began. |
| 13 December 2026 | The project's written vision was documented as Version 0.1. |
| 15 December 2026 | Chess.com added its Tricky move classification to Game Review. |

The original project vision, dated 13 December 2026, already described an engine that balances objective chess strength with practical difficulty, preferring difficult continuations when the objective evaluations are sufficiently close.

Chess.com's Tricky classification describes a good move or inaccuracy that puts the opponent in a difficult position, including moves involving sacrifices or tactical threats.

There is an obvious conceptual overlap, particularly in identifying moves that create practical difficulty.

However, the intended scope of this project is broader than classifying moves after a game:

**The project aims to develop an engine that deliberately selects practically difficult continuations while maintaining acceptable objective playing strength.**

It also intends to investigate the identification and ranking of such moves as part of its practical-complexity research.

The Tricky classification was introduced on 15 December 2026, after the project's development had begun and after its written vision had been documented.

The project therefore did not originate as a response to that feature.

This historical note records the project's development chronology. It is not an allegation that either party copied the other, nor a claim that related ideas have never been explored elsewhere.

**References:**

- [Chess.com — What's New on Chess.com](https://www.chess.com/blog/Product/whats-new-on-chess-com)
- [Chess.com Help Center — How are moves classified?](https://support.chess.com/en/articles/8572705-how-are-moves-classified-what-is-a-blunder-or-brilliant-etc)

---

## 9. Scope of Claims

This project does not claim:

- To be stronger than Stockfish.
- To have solved the problem of quantifying human chess difficulty.
- That every complicated move is objectively good.
- That its proposed complexity-ranking mechanism is already implemented or proven.
- That no other engine or researcher has explored related ideas.

Its ambition is to investigate and build a technically serious chess engine around a distinctive playing objective:

**Play sound chess. Create difficult decisions. Make every move count.**