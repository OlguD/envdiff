# envdiff

A fast, zero-dependency C++17 CLI tool and header-only library to compare multiple `.env` files, detect missing or mismatched keys with line numbers, and merge unique variables into a single file.

## Features
- **Multi-file comparison:** Compare 2 or more `.env` files against a base file.
- **Line-accurate reporting:** Shows exact line numbers for missing, extra, and differing variables.
- **Smart merging:** Combine unique key-value pairs across all files into a single `.env` file without duplicates.
- **Header-only library:** Easily integrate `envdiff.hpp` into your own C++ projects.

---

## Quick Install (CLI)

Run this single command in your terminal (Linux / macOS) to download, compile, and install `envdiff` globally:

```bash
curl -fsSL https://githubusercontent.com | bash
```

### Manual Build (CMake or g++)
```bash
git clone https://github.com/OlguD/envdiff.git
cd envdiff
g++ -std=c++17 -O3 -Iinclude src/main.cpp -o envdiff
sudo mv envdiff /usr/local/bin/envdiff
```

---

## CLI Usage

Compare two or more `.env` files (the first file is treated as the base reference):
```bash
envdiff .env.example .env .env.prod
```

---

## C++ Library Usage

Since `envdiff` is a **header-only** library, you can use it in your own C++ projects in two ways:

### Option 1: Direct Download (`curl`)
Download `envdiff.hpp` directly into your project's include folder:
```bash
curl -O https://githubusercontent.com
```

### Option 2: CMake `FetchContent`
Add this to your `CMakeLists.txt`:
```cmake
include(FetchContent)
FetchContent_Declare(
    envdiff
    GIT_REPOSITORY https://github.com/OlguD/envdiff.git
    GIT_TAG main
)
FetchContent_MakeAvailable(envdiff)

target_link_libraries(your_target PRIVATE envdiff_lib)
```

### Example Code
```cpp
#include "envdiff.hpp"

int main() {
    auto env1 = envdiff::parseFile(".env");
    auto env2 = envdiff::parseFile(".env.prod");

    envdiff::compareEnvFiles({".env", ".env.prod"}, {env1, env2});
    envdiff::createMergedEnvFile({".env", ".env.prod"}, {env1, env2});

    return 0;
}
```
