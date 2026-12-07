# Why version 11

Stockfish 11 (January 2020) is the last version that uses only the classical evaluation.

| Criterion | Stockfish 11 | Stockfish 12 onward |
|---|---|---|
| Evaluation | Handcrafted | NNUE neural network |
| Extra memory for evaluation | Minimal | The network takes tens of MB |
| Vector instructions (SIMD) | Not needed | Strongly recommended |

Retrofish's consoles have between 256 KB and 64 MB of RAM and, with exceptions like the Xbox, no SIMD
instructions useful for NNUE, so version 11 is the realistic choice.

!!! warning "To verify"
    Confirm the Stockfish 12 network size in its release notes before citing it.
