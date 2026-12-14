# M0: Inventory Command Loop — Project Brief

Dec 10, 2026

## Overview

Build a command-line program that keeps an in-memory inventory and changes it in response to typed commands. Expect it to take 2 sessions (about 2 hours total).

This is the first component of the inventory engine. Later milestones keep this program and add to it:

| Milestone | Adds | Reading |
| --- | --- | --- |
| **M0 (this project)** | Command loop, state, input validation | PPP3 Ch 2–4 |
| M1 | `Item`/`Inventory` classes that enforce their own rules | PPP3 Ch 7–8, 12 |
| M2 | Every accepted command appended to a log file, replayed on startup (a write-ahead log) | PPP3 Ch 9 |
| M3 | Binary records, checksums, crash recovery | PPP3 Ch 15–17 |
| M4 | Better containers, snapshots, tests | PPP3 Ch 18–21 |

**The one idea to take from M0:** a command either fully succeeds or changes nothing. In M2, only commands that succeed get written to the log. If a bad command could partly change state, replaying the log would rebuild the wrong inventory. In a game economy, that's how items get duplicated.

## Requirements

The program shows a `>` prompt, reads one command at a time from standard input, and handles these five commands:

| Command | Behavior | Output on success |
| --- | --- | --- |
| `add <name> <n>` | Adds `n` to the item's count, creating the item if it doesn't exist | `added 3 sword (now 3)` |
| `remove <name> <n>` | Subtracts `n` from the item's count | `removed 1 sword (now 4)` |
| `show` | Lists every item with its count, in the order they were first added | `sword: 4` (one line per item) |
| `help` | Lists the commands | Your own wording |
| `quit` | Exits the program with status 0 | Nothing |

**Business rules (invariants):**

1. An item's count is never negative.
2. An item whose count reaches 0 is removed from the inventory.
3. Item names are single words and case-sensitive (`Sword` and `sword` are different items).
4. `n` must be a whole number of at least 1.
5. A command that fails changes nothing and prints a single line starting with `error:` that says what was wrong.
6. Bad input never crashes the program or makes it loop forever. After an error, the next command works normally.
7. End of input (Ctrl+D) exits cleanly, the same as `quit`.

## Constraints

These limits are deliberate. Each tool you're not allowed yet becomes the lesson of a later milestone, and you'll understand it better after doing without it.

| Use | Don't use yet | Why |
| --- | --- | --- |
| `struct Item { std::string name; int count; };` | `class`, private members | M1 is about making the data protect itself |
| `std::vector<Item>` | `std::map`, `std::unordered_map` | Writing a lookup by hand shows what a map does for you (M4) |
| Free functions | Templates, lambdas, `auto` everywhere | Explicit types keep the code readable while you learn |
| `std::cin`, `std::cout`, `std::getline` | Files | Files are M2 |
| Return values and early returns to report errors | Exceptions, if they're new to you | PPP3 Ch 4 covers them; that reading is optional here |

**Code structure:**

- One file, `main.cpp`, in the `m0-inventory` folder of your `cpp-journey` repo.
- `main` contains only the loop and the decision about which command to run. Each command's work happens in its own function.
- Write at least these functions (the exact signatures are up to you):
    - `find_item` returns the position of an item in the vector, or a value meaning "not found"
    - `add_item` and `remove_item` do the change, or report why it can't be done
    - `print_inventory` handles `show`
- It compiles with **zero warnings** under `make` (which runs `-Wall -Wextra -Wpedantic` plus the sanitizers).

## Acceptance tests

The project is accepted when it passes every test below. Your error wording can differ, as long as each error is one line starting with `error:`.

**Normal use:**

```
> add sword 3
added 3 sword (now 3)
> add potion 5
added 5 potion (now 5)
> add sword 2
added 2 sword (now 5)
> remove sword 1
removed 1 sword (now 4)
> remove potion 5
removed 5 potion (now 0)
> show
sword: 4
> quit
```

**Edge cases** (run `show` after each to confirm nothing changed):

| # | Input | Expected |
| --- | --- | --- |
| 1 | `remove shield 1` | `error: no shield in inventory` |
| 2 | `remove sword 99` (sword has 4) | `error: only 4 sword, can't remove 99`; sword stays 4 |
| 3 | `add sword 0` | Error; amount must be at least 1 |
| 4 | `add sword -5` | Error; amount must be at least 1 |
| 5 | `add sword banana` | Error; the next command still works |
| 6 | `add sword` (missing amount) | Error, or waits for the amount; either is fine if it doesn't break |
| 7 | `fly away` | `error: unknown command 'fly'` |
| 8 | Ctrl+D at the prompt | Exits cleanly, no infinite loop |
| 9 | `show` on an empty inventory | A message such as `(empty)` |
| 10 | Same session as above, with the sanitizers on | No AddressSanitizer or UBSan report |

Test 5 is the important one. When `cin >>` reads a word where it expects a number, `cin` goes into a failed state and every later read fails too. Find out what that looks like before you fix it.

## Suggested plan

Get each step compiling and running before you start the next one. A small program that works beats a big one that doesn't compile.

**Session 1: the normal path (about 60 min)**

- [ ] Read PPP3 Ch 2–3 for about 15 min: `string`, `vector`, `while`, `if`
- [ ] Run `cj new m0-inventory` and check that `make run` prints the hello message
- [ ] Write a loop that reads a command word and echoes it back; `quit` exits
- [ ] Add `struct Item` and the vector, then `add` and `show`
- [ ] Add `find_item` and use it so `add` increases an existing item instead of duplicating it
- [ ] Add `remove`, including deleting items that reach 0
- [ ] `cj save "M0: add/remove/show working"`, then `cj log`

**Session 2: make it hard to break (about 60 min)**

- [ ] Read PPP3 Ch 4 for about 15 min, focusing on input errors and checking `cin`'s state
- [ ] Run edge cases 1–10 and write down which ones fail
- [ ] Fix them one at a time; run the whole table again after each fix
- [ ] Add `help`
- [ ] Go through the review checklist below on your own code
- [ ] `cj save "M0: input validation, all acceptance tests pass"`, then `cj log`

**Stretch goals (only after everything above is done):**

- Accept item names regardless of case (`Sword` and `sword` become one item)
- A `count <name>` command that prints one item's count
- Put the edge cases in a text file and run `./app < tests.txt`. Feeding a file to standard input is your first automated test.

## Definition of done and review checklist

M0 is done when every box below is ticked. Then submit it for review by pasting `main.cpp` and your latest `LOG.md` entry into a Claude session.

**Done:**

- [ ] All acceptance tests pass, edge cases included
- [ ] `make` gives zero warnings, and no sanitizer reports appear
- [ ] Committed and pushed with `cj save` and a message that says what changed
- [ ] `LOG.md` has an entry for each session

**Review your own code before submitting.** These are the questions a reviewer will ask:

- [ ] **Names:** can someone tell what each variable and function does from its name alone? No `x`, `temp` or `data`.
- [ ] **Functions:** does each function do one thing? Is `main` short enough to read at a glance?
- [ ] **No repeated code:** is the find-the-item loop written once, in `find_item`, and not copied into `add` and `remove`?
- [ ] **Check, then change:** does every command validate everything first and only then modify the vector? (This is the rule the M2 log depends on.)
- [ ] **Copies:** are `Item`s and the vector passed by reference where the function changes them, and by `const` reference where it only reads them?
- [ ] **Magic values:** if `find_item` uses a special value for "not found", is it named instead of a bare `-1`?
- [ ] **Comments:** do they explain *why*, not *what*? `// remove empty items so show never prints 0` is useful. `// loop over vector` is not.

## Resources and getting help

**Reading:**

| Topic | PPP3 | C++ Primer (5th ed.) |
| --- | --- | --- |
| `string`, `vector`, loops | Ch 2–3 | §3.2–3.3 |
| Structs | Start of Ch 8 (optional for now) | §2.6.1 |
| Handling input errors | Ch 4 | §8.1.2 (condition states) |

**When you're stuck, in this order:**

1. Read the first compiler error only, carefully. Fix it and recompile; later errors are often caused by the first one.
2. Add a temporary `std::cerr` line to print the values you think you have.
3. Run `make debug`, set a breakpoint (`break remove_item`), then use `run`, `next` and `print`.
4. After about 20 minutes stuck on one thing, ask for a **hint**, not a solution. Include what you expected, what happened, and what you've tried. Writing that out often solves the problem by itself; developers call this rubber-duck debugging.

**Next:** M1 replaces `struct Item` with classes that make a negative count impossible instead of just checked for. Reading: PPP3 Ch 7–8.
