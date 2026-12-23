# ChronoCapsule by Misbah Tariq (250901047)

A Pokémon inspired time capsule vault that compares three data structures written from scratch in C++.

## Problem
Store capsules with unique IDs and search, update, delete and query them efficiently as the dataset grows. Dataset: 100,000 synthetic records.

## Data structures compared
- Dynamic Array
- Doubly Linked List
- AVL Tree

An undo stack and a due queue support the program.

## Build and run
Console (from `src`):

    g++ -std=c++17 -O2 main.cpp -o chronocapsule
    .\chronocapsule.exe

GUI (needs raylib 5.5, adjust the path to yours):

    g++ -std=c++17 gui.cpp -o gui.exe -I C:\raylib-5.5_win64_mingw-w64\include -L C:\raylib-5.5_win64_mingw-w64\lib -lraylib -lopengl32 -lgdi32 -lwinmm -static
    .\gui.exe

Regenerate the data (from `data_scripts`; the loader handles commas in catchphrases):

    g++ generate_data.cpp -o generate_data
    .\generate_data.exe

Plots (from the project root):

    pip install pandas matplotlib
    python benchmarks/plot_results.py

## Benchmark summary (N = 100,000)
| Structure | Load (ms) | Operations (ms) | Memory (MB) |
|---|---|---|---|
| Dynamic Array | 63.1 | 3935.7 | 19.00 |
| Doubly Linked List | 61.0 | 24555.8 | 16.02 |
| AVL Tree | 505.7 | 184.8 | 16.78 |

Operations: 10,000 ID searches and 20 mood range queries. Memory is the calculated structure size.

**Best:** AVL Tree. **Worst:** Doubly Linked List.

## Credits
Pokémon characters and images © Nintendo / Creatures Inc. / GAME FREAK inc.
This is a non-commercial student project, not affiliated with or endorsed by them.
The rest of source code is my own work.
