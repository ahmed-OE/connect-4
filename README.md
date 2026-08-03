# Connect Four: Minimax vs Genetic Algorithm

A C++ implementation of Connect Four featuring two different AI approaches — a bitboard-based **Minimax** engine with alpha-beta pruning and transposition tables, and a **Genetic Algorithm** that evolves strategy weightings in real time. Pit them against each other, play against either one, or watch them fight it out.

> ⚠️ This project uses `windows.h` and `conio.h` for console color output and input, so it currently **builds on Windows only** (e.g. with Visual Studio or MinGW).

## Features

- **Minimax AI** — bitboard board representation, alpha-beta pruning with a PVS-style search, Zobrist hashing, and a transposition table for fast, strong play up to depth 16.
- **Genetic Algorithm AI** — evolves a population of "chromosomes" (weighted strategy preferences) each turn through selection, crossover, and mutation, then plays the move its best chromosome recommends.
- **Three game modes**: Minimax vs GA, Human vs Minimax, Human vs GA.
- **Debug modes** for both AIs — watch the Minimax search scores per column update live, or watch the GA's generations and fitness scores evolve.
- Colored console board rendering (X / O in distinct colors).

## Project Structure

| File           | Description |
|----------------|--------------|
| `main_algo.cpp` | Entry point — main menu and the three game loops. |
| `board.h`       | Board representation, rendering, win-checking, and char-board ↔ bitboard syncing. |
| `minimax.h`     | Bitboard state, Zobrist hashing, transposition table, and the minimax/alpha-beta search. |
| `genetic.h`     | Chromosome definition, strategy library, fitness evaluation, and the GA evolution loop. |

## How It Works

### Minimax Engine (`minimax.h`)
- The board is represented as two 64-bit bitboards (one per player), using a 7-bit-per-column layout.
- Win detection is done with fast bitwise shifts (`has_won`).
- Search uses alpha-beta pruning with a **Principal Variation Search** optimization (null-window searches on non-first moves) and **iterative deepening** up to `DEPTH_LIMIT` (16 plies).
- A **transposition table** (8M entries) keyed by a Zobrist hash avoids recomputing previously seen positions, storing exact/lower/upper bound flags.
- Moves are searched center-out (`{3, 2, 4, 1, 5, 0, 6}`) for better alpha-beta cutoffs, with the TT's best move tried first.
- Immediate wins/blocks are checked before the full search kicks in.
- Positional evaluation uses a static weight table that favors central squares.

### Genetic Algorithm (`genetic.h`)
- Each "chromosome" is a set of 9 weights, one per hand-crafted strategy (e.g. `MAKE3_CENTER`, `BLOCK3`, `MOST_EMPTY`, etc.).
- On each GA turn, a fresh population of 40 chromosomes is evolved over 25 generations:
  - **Fitness** is measured by simulating several turns of self-play against a simple greedy opponent, rewarding wins, blocks, and connected pieces.
  - **Selection** uses a top-3 elite + tournament selection scheme.
  - **Crossover** blends three parents' weights gene-by-gene.
  - **Mutation** randomly perturbs weights, with periodic injection of hand-tuned "style" chromosomes (Attack / Defense / Center) to maintain diversity.
- The fittest chromosome's weights are then used to pick the actual move via `getAIMove`, which still checks for immediate wins/blocks before falling back to weighted strategy selection.

## Building

Using MSVC (Developer Command Prompt):
```bash
cl /EHsc /std:c++17 main_algo.cpp
```

Using MinGW:
```bash
g++ -std=c++17 -O2 main_algo.cpp -o connect4.exe
```

Then run the produced executable.

## Usage

On launch you'll see a menu:

```
============================
        Connect Four
============================
1. Minimax  vs  GA
2. Human    vs  Minimax
3. Human    vs  GA
4. Options
5. Quit
```

- **Human moves** are entered as a column letter `a`–`g`.
- **Options** lets you toggle debug output for the GA (per-generation fitness) and Minimax (live search scores, node counts, TT hits) independently.

## Known Issues / TODO

- Windows-only due to `windows.h` (console colors) and `conio.h` (`_getch`) — a cross-platform build would need to swap these out (e.g. ANSI escape codes + a portable "wait for keypress").
- `getAIMove` in `genetic.h` has a code path that falls through without returning a value if `mostEmptyColumn` is reached as a fallback — worth an explicit `return`.
- `board.h`'s `MoveData` struct is missing a trailing semicolon after its declaration (relies on compiler leniency in some setups) — recommended to add one for stricter standards compliance.
- No persistent learning: the GA re-evolves its population from scratch every single move rather than carrying knowledge between turns/games.

## License

Add your preferred license here (e.g. MIT).
