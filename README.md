# Typing Speed Tester with Multiple Practice Modes

A comprehensive console-based C++ application designed to improve typing speed and accuracy through multiple engaging practice modes. Built as a semester project for the Data Structures course (Fall 2025).

---

## Features

- **General Typing Test** — Type a randomly generated paragraph and get your WPM and accuracy
- **Challenge Mode** — Dynamic difficulty (Easy → Medium → Hard) with a 3-life system and time limits per line
- **Finger Practice** — Target specific fingers and get a weakness report on your most-confused keys
- **Weak Word Practice** — Personalized practice based on your most-mistaken words with graph-based recommendations
- **Programming Practice** — Type real C++, Java, and Python code chunks under a 2-minute session timer
- **Word Chain Mode** — Country-name word chain game where each country must start with the last letter of the previous one
- **Leaderboard System** — Persistent score tracking sorted by WPM
- **User Accounts** — Login, account creation, and per-user history

---

## Data Structures Used

| Data Structure | Where Used |
|---------------|------------|
| Binary Search Tree (BST) | Leaderboard — stores and retrieves scores sorted by WPM in O(log n) |
| Doubly Linked List | Attempt history — bidirectional traversal, keeps last 5 attempts |
| Circular Linked List | Challenge mode history — auto-rotates oldest entries, max 20 |
| Stack | Undo functionality in General Test; life tracking in Challenge Mode |
| Queue | Word buffer in General Test; line queue in Challenge Mode |
| Graph | Weak word recommendations; difficulty transition system |
| Hash Map (Unordered Map) | O(1) lookups — leaderboard entries, finger-to-key mappings, weak word tracking |
| Deque | Programming practice attempt history; used words in Word Chain Mode |
| Vector | Word lists, leaderboard entries, session results |

---

## Project Structure

```text
├── main.cpp              # Entry point, menus, user auth
├── Shahzaib.h/.cpp       # General Test, Weak Word Practice, LocalDBManager
├── AbdurRehman.h/.cpp    # Challenge Mode, Finger Practice, AbdurLeaderboards
├── Abdullah.h/.cpp       # Programming Practice, Word Chain Mode
├── CMakeLists.txt        # Build configuration
```

---

## How to Build & Run

**Requirements:** C++17 compiler (g++ recommended), CMake

### Using g++ directly

```bash
g++ -std=c++17 main.cpp Shahzaib.cpp AbdurRehman.cpp Abdullah.cpp -o main.exe
./main.exe
```

### Using CMake

```bash
mkdir build && cd build
cmake ..
cmake --build .
./main
```

### Required data files

(Must be in the same directory as the executable)

- `easy_lines.txt`, `medium_lines.txt`, `hard_lines.txt` — lines for Challenge Mode
- `countries.txt` — country list for Word Chain Mode
- `users.txt` — auto-created on first account registration

---

## Team

| Member | Roll No | Module |
|---------|----------|---------|
| M. Shahzaib | FA24-BSE-038 | General Test, Weak Word Practice |
| Abdur Rehman | FA24-BSE-004 | Challenge Mode, Finger Practice |
| M. Abdullah | FA24-BSE-023 | Programming Practice, Word Chain Mode |

---

**Submitted to:** Sir Attique Ahmed Zafar — BSE-3A, Fall 2025
