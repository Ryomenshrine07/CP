# Tech Stack

## Language
- C++ (C++17 or later)

## Libraries
- Standard Library only. The dominant include is `#include <bits/stdc++.h>` (GCC catch-all header).
- Some older solutions use individual includes (`<iostream>`, `<vector>`, `<algorithm>`, etc.).

## Build / Compile
There is no build system (no CMake, Makefile, etc.). Each file is compiled independently.

Typical compile command:
```bash
g++ -std=c++17 -O2 -o solution <filename>.cpp
```

Run with:
```bash
./solution < input.txt
```

## Testing
- The repo uses the **Competitive Programming Helper (cph)** VS Code extension for running test cases. Test case definitions are stored in `.cph/` folders as `.prob` JSON files.
- There is no formal test framework. Verification is done via stdin/stdout against expected outputs.

## Key Conventions for Compilation
- `#define int long long` is commonly used — paired with `int32_t main()` as the entry point to avoid conflicts.
- `using ll = long long;` is an alternative alias used in some files.
- `#define endl '\n'` is used for faster output flushing.
- `ios::sync_with_stdio(false); cin.tie(nullptr);` is standard in every `main()` for fast I/O.
