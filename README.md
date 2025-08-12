# Straights (C++)

A command-line card game implemented in modern C++ (C++14).  
It features modular components for cards, players (human/computer), game rounds, and a simple menu loop, built with a minimal `makefile`.

---

## Features
- Modular design: `Card`, `Deck`, `Player` (Human/Computer), `Game`, `GameRound`, `GameMenu`
- Standard C++14, no external libraries
- Clean build via `make` (objects/deps tucked into `build/`)
- Headers in `include/`, sources in `src/`

---


## Build
make

This compiles sources from src/ into build/ and links the straights executable at the project root.

## Clean artifacts:
make clean

## Run:
./straights

Follow the on-screen prompts to configure players and play rounds.