# Working of a Chess Engine

## State Representation  
A chess engine encodes the entire game state so it can generate moves and evaluate positions.  At minimum, this includes the placement of all pieces plus standard auxiliary information: side to move, castling rights, possible en passant target square, and a half-move counter for the 50-move rule【2†L15-L20】.  Engines often also maintain a move counter (full move number) for notation and protocol, although the half-move clock is what matters for draws.  Each position is typically associated with a unique Zobrist hash key (generated from piece locations, side, castling and en passant status) to index transposition tables【21†L28-L32】.  In addition, the engine tracks historical data needed for draw rules: e.g. repetitions of positions and the reversible-move count【5†L130-L135】【19†L89-L98】.  In practice these might be stored via a hash of past positions rather than raw history (to save memory)【19†L89-L98】【5†L130-L135】.  

**Key state data include:**  
- Piece placement (often in bitboards or arrays)【2†L15-L20】.  
- Side to move (White or Black)【2†L15-L20】.  
- Castling rights (which rook/king moves are still allowed)【2†L15-L20】.  
- En passant target square (if the last move was a two-square pawn advance)【2†L15-L20】.  
- Half-move clock (count of reversible moves for the 50-move rule)【2†L15-L20】.  
- A Zobrist hash key of the full position (used as a lookup index)【21†L28-L32】.  
- Draw-related flags: threefold/fivefold repetition tracking and 50-move-rule counter【5†L130-L135】【19†L89-L98】.  

This complete data set (often equivalent to a FEN/EPD) defines the game state for move generation, rule checking, and evaluation.

## Search Algorithm  
Modern engines use a **depth-limited Minimax search** enhanced by **alpha-beta pruning**.  Chess is a deterministic, perfect-information, zero-sum game, so Minimax (or its Negamax variant) correctly models optimal play【19†L113-L120】【29†L15-L24】.  Alpha-beta pruning is applied to prune branches that cannot affect the final decision: it keeps two bounds (α and β) representing the best guaranteed scores for the maximizing and minimizing players【29†L21-L24】.  By maintaining these bounds, large parts of the tree are pruned without losing accuracy【29†L15-L23】【29†L97-L105】.  In fact, with good move ordering, alpha-beta can reduce the node count dramatically (in the best case to about the square root of the full minimax tree)【29†L97-L105】.  

Typical search enhancements include:  
- **Iterative Deepening:** The engine repeats the search to increasing depths (depth 1, 2, 3, …) so that at any time it has a complete best-move result up to the last finished depth【8†L142-L149】.  This way a move is always available even if time runs out【8†L149-L152】.  
- **Move Ordering:** Before fully searching, moves are scored and tried in a heuristic order so that good moves are searched first.  Good ordering yields more pruning【29†L97-L105】.  Common ordering priorities are: principal-variation moves from the previous iteration, the hash table move, winning captures, promotions, killer moves, and history-heuristic moves【16†L120-L127】.  
- **Transposition Tables:** The engine caches previously evaluated positions (via their Zobrist key) to avoid redundant search.  A transposition table (hash table) returns stored scores or best moves for repeated positions【21†L28-L32】.  This also helps enforce draw rules by detecting position repetitions efficiently【5†L130-L135】【21†L28-L32】.  
- **Quiescence Search:** At leaf nodes of the main search, the engine often extends with a quiescence search that only considers forcing moves (typically captures, checks, promotions) to reach a “quiet” position before evaluating【12†L15-L23】.  This avoids the horizon effect where a sudden capture might be overlooked at the depth cutoff.  

These techniques together allow the engine to search much more deeply than a naive breadth-first approach.

## Node Structure  
Conceptually, each node in the search tree represents a single game state (the board plus all state variables) and the result of playing a move to get there.  A node’s data includes the full position (as above) and an evaluation score.  In a simple tree representation one might include pointers to a parent and to all children.  In practice, depth-first search (alpha-beta) does not store the entire tree: it only keeps the current path of nodes from the root down to the current node in memory【30†L114-L118】.  The engine generates child positions on the fly by making and unmaking moves.  (Because of transpositions, the search structure is actually a DAG rather than a strict tree【30†L68-L72】.)  

Nonetheless, each conceptual node involves:  
- The complete position state (pieces, side to move, castling/en-passant, etc.).  
- Any special rule flags or counters at that point (e.g. updated 50-move counter, repetition count)【5†L130-L135】【19†L89-L98】.  
- A (partial) static evaluation of the position (see below).  
- In theory, links to its parent node (the move that led here) and to child nodes (moves to be searched).  

Most engines implement this via recursion and a move stack rather than explicit data structures for all nodes.  The Zobrist hash key often **is** stored or computed incrementally so that if a repeated position is reached it can be recognized【30†L68-L72】【21†L28-L32】.  Any time a draw by repetition or 50-move rule can be identified, the engine assigns it an appropriate score and prunes that branch【5†L130-L135】【19†L89-L98】.

## Move Generation  
The engine uses a move-generator function to enumerate all legal moves from a given position.  This is a key first step in search【2†L79-L84】.  The generator considers every piece of the side to move and generates pseudo-legal moves according to its movement rules.  For each pseudo-legal move, the engine:  

- Makes a copy (or an incremental update) of the board and state, then performs the move on that copy.  
- Updates all state metadata (e.g. remove captured piece, update castling rights, set/reset en passant square, increment or reset the half-move clock, etc.).  
- Checks legality: for instance, if the move leaves the own king in check, it is discarded (not added).  

All surviving moves are valid child states.  The move list is returned to the search as a vector of new nodes or position states to explore.

## Initial Heuristic Evaluation  
Before deep search begins, the engine often assigns a quick static score to each generated move’s resulting position.  This “initial evaluation” helps guide move ordering.  A typical evaluation function computes factors such as: material balance, piece mobility/activity, king safety, pawn structure, control of key squares, and coordination of pieces【25†L117-L123】.  (For example, material might be scored with pawn=1, knight/bishop=3, rook=5, queen=9, with centipawn precision【25†L126-L133】.)  Other factors can include mobility (number of moves available), penalties for exposed kings, doubled/isolated pawns, etc.  These static scores are **not** final outcomes but are used to sort or prioritize moves.  

In practice, many engines do not fully sort the entire move list by evaluation (which is expensive).  Instead, they assign heuristic “move scores” (such as capturing the most valuable victim with the least valuable attacker)【16†L120-L127】 or use history-based scores, and then select moves in roughly decreasing order of those scores.

## Move Ordering  
Good move ordering is crucial.  Before recursing into each child, the engine tries moves in an order likely to produce alpha-beta cutoffs early.  Common heuristics (in order of testing) include:  
1. **Hash move:** The best move from the transposition table for this position, if available.  
2. **PV move:** The principal variation (best line) move from the previous iterative-deepening iteration (this is often implicitly given by the hash move).  
3. **Captures/Promotions:** Sorted by static capture value (e.g. most valuable captured piece first)【16†L120-L127】.  
4. **Checks:** Moves that give check are often tried early.  
5. **Killer moves:** Historically successful non-captures at the same depth.  
6. **History heuristic:** A score based on how often moves have been good in the past【16†L120-L127】.  
7. **Other non-captures:** Often sorted by history or a small static score.  

By exploring strong-looking moves first, alpha-beta pruning becomes much more efficient: in the best case almost every branch after the first can be cut【29†L97-L105】【16†L120-L127】.  If moves were ordered in the worst possible way, alpha-beta would search as many nodes as plain Minimax.  Thus much effort is spent on move-scoring and ordering【29†L97-L105】【16†L120-L127】.

## Search Process (Alpha-Beta Minimax)  
The core search is a recursive Minimax (often implemented as Negamax).  At each node, the engine alternates perspectives: one level assumes the side to move **maximizes** the score, the next level assumes the opponent **minimizes** it【8†L44-L52】【19†L113-L120】.  In Negamax form, both sides use the same code and scores are negated on the way back up.  

Alpha-beta keeps track of two bounds: α (the best score found so far along the path to the root for the maximizing player) and β (the best for the minimizing player).  If during search a move causes the score to exceed β (at a maximizing node) or go below α (at a minimizing node), the rest of that node’s moves can be skipped (pruned)【29†L15-L24】【29†L97-L105】.  Thus:  
- **Max nodes:** choose the move with the highest score among children, updating α as we go.  
- **Min nodes:** choose the move with the lowest score, updating β.  

The engine stops searching a branch when:  
- A terminal position is reached (checkmate, stalemate, or draw by repetition/50-move). In these cases it assigns the appropriate extreme score (e.g. +∞ for a win, 0 for draw).  
- The maximum search depth is reached. At depth-limit (or in *quiescence* extension), it calls the evaluation function (static positional score)【12†L15-L23】.  

Because of quiescence search, evaluation at “leaf” nodes is usually done on positions where no immediate capture or check sequence is lurking, so as to avoid the horizon problem【12†L15-L23】.

## Backpropagation of Scores  
After reaching leaf nodes (terminal or depth limit), the engine propagates scores up the tree.  Each parent node updates its best score from its children: a Max node takes the maximum of its children’s evaluations, and a Min node takes the minimum (in Negamax code this is handled by negating the returned scores)【8†L44-L52】【19†L113-L120】.  These values flow up until the root.  In other words, each node’s evaluation reflects the best achievable outcome from that position under perfect play. 

## Determining the Best Move  
Once the search from the root is complete (at the given depth), the engine selects the child move of the root that has the best evaluation score.  That move is the engine’s chosen move.  If iterative deepening is used, the search may run to multiple depths; at each depth the current best move is saved, so if time runs out early the last fully completed iteration’s best move is used【8†L149-L152】. 

In summary, the engine repeatedly:  
1. Generate all legal moves for the current position.  
2. (Optionally) statically score each move and order them.  
3. Recursively search each move via alpha-beta minimax (including quiescence).  
4. Track α/β to prune unpromising branches.  
5. Use a transposition table (with Zobrist keys) to reuse results of identical positions【21†L28-L32】.  
6. Upon completion, choose the move with the best backed-up evaluation.  

This cycle is repeated each time the engine must play, forming the core loop of modern chess engine search【19†L109-L117】【29†L97-L105】.

**Sources:** Authoritative references on computer chess (Chessprogramming wiki, engine tutorials, and technical blogs) have been used to confirm each detail【2†L15-L20】【5†L130-L135】【8†L38-L41】【12†L15-L23】【16†L120-L127】【21†L28-L32】【25†L117-L123】【29†L15-L24】【29†L97-L105】.