# Turn-Based Battle Simulator

A console-based turn-based RPG combat simulator written in **C++** using the C++ Standard Library.

## Features

- Turn-based 1v1 combat between a player-controlled character (`Player`) and an AI-controlled enemy (`Enemy`) built on a shared `Character` base class.
- Combat actions: **Basic Attack**, **Defend** (reduces incoming damage), and **Special Skill** (higher damage multiplier at a mana cost).
- Controlled random damage variation (`-15%` to `+15%`) via `std::mt19937` and `std::uniform_int_distribution`, with damage clamped at `>= 0` when defense exceeds attack.
- Input validation for menu choices and out-of-mana checks.
- Battle summary plus replay/exit option after each match.

## Requirements & C++ Standard

- **OS:** Windows (console)
- **Compiler:** `g++` (tested with `g++ 4.9.2` using `-std=c++14`; compatible with `-std=c++17` on newer compilers)
- **Dependencies:** C++ Standard Library only

## How to Compile and Run

From the project root directory:

```text
g++ -std=c++14 -Wall -Wextra src/main.cpp src/Character.cpp -o battle.exe
.\battle.exe
```

## Controls and Combat Rules

- Choose actions by entering `1` (Basic Attack), `2` (Defend), or `3` (Special Skill).
- Defending reduces incoming damage while active until the defender's next turn begins.
- Special skills require enough remaining mana; if mana is insufficient, you can pick another action.
- Battle ends when either character's HP reaches `0`, followed by a summary and a prompt to play again (`1`) or exit (`2`).

## Basic Architecture

- `src/Character.h` & `src/Character.cpp`: `CombatAction` enum, base `Character` class (HP, mana, defense state, status display), and derived `Player` and `Enemy` classes.
- `src/main.cpp`: Damage calculation (`std::mt19937`), input validation, turn loop, enemy AI turn execution, battle summary, and replay loop.
