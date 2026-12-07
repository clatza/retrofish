# Architecture

```mermaid
flowchart TB
  subgraph Core["Shared core (C++)"]
    SF["Trimmed Stockfish 11<br/>single thread, no UCI or I/O"]
    API["Minimal API<br/>position · legal moves · think(time or nodes)"]
    SF --> API
  end
  subgraph Platform["Per-console layer"]
    T["Timer and memory"]
    GUI["UI: board, controller, menus"]
    B["Benchmark mode"]
  end
  API --> GUI
  API --> B
  T --> SF
```

## Planned engine changes

- Remove threads (`std::thread`) and the UCI interface.
- Replace the system clock with each console's timer.
- Shrink the transposition table and the pawn and material tables to fit.
- Build without exceptions or RTTI to reduce executable size.

## Each game's interface

Rules and move validation come from Stockfish itself, so each interface only draws, reads the
controller and calls the API.
