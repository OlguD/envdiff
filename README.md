# envdiff

A fast, zero-dependency C++17 CLI tool and header-only library to compare multiple `.env` files, detect missing or mismatched keys with line numbers, and merge unique variables into a single file.

## Features
- **Multi-file comparison:** Compare 2 or more `.env` files against a base file.
- **Line-accurate reporting:** Shows exact line numbers for missing, extra, and differing variables.
- **Smart merging:** Combine unique key-value pairs across all files into a single `.env` file without duplicates.
- **Header-only library:** Easily integrate `envdiff.hpp` into your own C++ projects.

## Build & Install

### Using CMake (Recommended)
```bash
git clone https://github.com
cd envdiff
mkdir build && cd build
cmake ..
cmake --build .

# Optional: Install globally to system PATH
sudo cmake --install .
```

### Quick Compile (g++)
```bash
g++ -std=c++17 -O3 -Iinclude src/main.cpp -o envdiff
```

## CLI Usage
```bash
envdiff .env.example .env .env.prod
```

## Library Usage
Copy `include/envdiff.hpp` into your project and include it:
```cpp
#include "envdiff.hpp"

int main() {
    auto env1 = envdiff::parseFile(".env");
    auto env2 = envdiff::parseFile(".env.prod");
    envdiff::compareEnvFiles({".env", ".env.prod"}, {env1, env2});
    return 0;
}
```
