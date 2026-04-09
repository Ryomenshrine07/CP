# Project Structure

## Layout
```
/                           # Root — standalone problem solutions
├── Leet*.cpp               # LeetCode solutions (named by problem number)
├── *.cpp                   # Other CP problems (CodeChef, misc platforms)
├── Codeforces Round */     # Contest folders — one per round
│   ├── A.cpp, B.cpp, ...  # Solutions named by problem letter
│   └── .cph/              # CPH test cases for that contest
├── lean_Trie/              # Data structure learning subfolder
│   └── trie.cpp
├── DisjoinSetUnion.cpp     # Standalone DS implementations
├── input.txt / output.txt  # Manual I/O test files
├── .cph/                   # CPH test case files for root-level solutions
└── .kiro/                  # Kiro steering and settings
```

## Conventions
- Each `.cpp` file is fully self-contained (single-file solution with `main()`).
- Codeforces contest solutions go in a dedicated folder named after the round (e.g., `Codeforces Round 1062/`).
- LeetCode solutions are kept at the root, named `Leet<number>.cpp`.
- Compiled binaries (no extension or `.exe`) may exist alongside source files — these are build artifacts and should be ignored.
- Most files follow a template with comment blocks for: `// Problem Statement`, `// Small Observations`, `// Thoughts` — used for reasoning through the problem before coding.
- The `solve()` function pattern is standard: `main()` calls `solve()`, which reads test count `t` and loops over cases.
