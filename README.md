# 🏝️ Castaways – Island Survival

> Turn-based survival game played from the terminal, written in C99.
> Project for **[CT0665] Introduction to Computer Programming** – A.Y. 2026/2027.

A merchant ship was wrecked during a storm and a small group of survivors has washed ashore on an unknown island. Lead the castaways: explore a procedurally generated island, gather food, water and materials, build tools and face wild animals.

The only way out is the old abandoned **lighthouse**. To relight it you need the **Lamp Oil**, the **Lighthouse Lens** and the **Lighthouse Key**, hidden in three places on the island. You have **30 days** before the hurricane season arrives.

---

## Features

Progress tracker:

- [ ] Main menu (New Game, Credits, Quit)
- [ ] Hidden Cheats menu (unlocked by typing SOS in Morse code: `. . . - - - . . .`)
- [ ] Procedural 9×9 island map (beach border, camp in the center, random inner terrain)
- [ ] Special locations: Shipwreck, Coral Cave, Jaguar's Den, Lighthouse
- [ ] Day cycle and Evening phase (food/water consumption, health loss, death)
- [ ] Expeditions (max 8 steps, `w` `a` `s` `d` to move, `r` to return)
- [ ] Terrain events: Beach, Forest, Swamp, Hill, Spring, Path
- [ ] Combat system with Fatal Blow and damage
- [ ] Gather nearby resources and Rest
- [ ] Workshop: Rope, Herbal infusion, Fishing net, Cistern
- [ ] Coral Cave riddle (Tribonacci check, recursive)
- [ ] Final mission: Mastermind-style padlock on the lighthouse
- [ ] Team of castaways as a dynamic linked list
- [ ] Input validation for invalid moves and values
- [ ] Doxygen documentation

## Requirements

- GCC with C99 support
- Only the C standard library is used
- Tested on: Linux (Ubuntu) / Windows <!-- update when tested -->

## Build

From a Linux (Ubuntu) terminal, in the project folder:

```bash
gcc -std=c99 -Wall -Wextra -o castaways <SOURCE FILES>
```

<!-- Replace <SOURCE FILES> with the actual .c files, e.g. main.c map.c team.c -->

Or, if you use the Makefile:

```bash
make
```

## Run

```bash
./castaways
```

### Fixed seed (for testing)

The random generator uses `srand()`. To reproduce the same map while testing, set the seed constant in <!-- file name --> :

```c
#define SEED <value>   /* use time(NULL) for a random game */
```

## How to play

### Camp menu

| Option | Action | Takes the whole day? |
|---|---|---|
| 1 | Go on an expedition | Yes |
| 2 | Gather nearby resources | Yes |
| 3 | Rest (+3 health each) | Yes |
| 4 | Storehouse and Team | No |
| 5 | Workshop | No |
| 6 | Quit to main menu | No |

### Expedition controls

| Key | Move |
|---|---|
| `w` | up |
| `a` | left |
| `s` | down |
| `d` | right |
| `r` | return to camp |

### Map legend

Lowercase = revealed but not visited, uppercase = visited, `?` = hidden.

| Symbol | Meaning |
|---|---|
| `#` | Castaway |
| `@` | Camp |
| `b` / `B` | Beach |
| `f` / `F` | Forest |
| `p` / `P` | Swamp |
| `c` / `C` | Hill |
| `o` / `O` | Spring |
| `-` / `=` | Path |
| `r` / `R` | Shipwreck |
| `g` / `G` | Coral Cave |
| `t` / `T` | Jaguar's Den |
| `l` / `L` | Lighthouse |

### Win and loss

- **Victory**: reach the lighthouse with the three key items and at least 10 Wood, then crack the padlock combination.
- **Game over**: all castaways die, or day 30 ends without the lighthouse being relit.

## Project structure

```
<!-- still to fill -->

```

## Documentation

The code is documented with [Doxygen](https://www.doxygen.nl/). To generate the documentation:

```bash
doxygen Doxyfile
```

The output is created in the `docs/` folder.

## Authors

- <!-- Andrea Macrì -->

---

*University project. Not intended for redistribution.*
