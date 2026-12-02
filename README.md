# envdiff

![envdiff demo](assets/demo.gif)

A fast, dependency-free `.env` file comparison tool and header-only library, written in C++17.

Find missing or mismatched variables across environments (local, staging, prod) with a single command.

## Features

- **Multi-file comparison:** Compare two or more `.env` files against a base file.
- **Line-level reporting:** Shows missing, extra and differing variables with their exact line numbers.
- **Smart merge:** Combines variables from different files into a single `.env` file without duplicates.
- **Header-only library:** Drop `envdiff.hpp` into your project and use it directly.
- **Zero dependencies:** Uses only the C++ standard library.

## Installation

### Quick install (Linux / macOS)

```bash
curl -fsSL https://raw.githubusercontent.com/OlguD/envdiff/main/install.sh | bash
```

### Build from source

Requirements: a C++17 compiler (GCC 8+, Clang 7+).

```bash
git clone https://github.com/OlguD/envdiff.git
cd envdiff
g++ -std=c++17 -O3 -Iinclude src/main.cpp -o envdiff
sudo mv envdiff /usr/local/bin/envdiff
```

## Usage

### CLI

The first file is treated as the base; the others are compared against it:

```bash
envdiff .env.example .env .env.prod
```

### C++ library

Copy `include/envdiff.hpp` into your project and include it:

```cpp
#include "envdiff.hpp"
```

## Supported `.env` format

```env
# Comment lines are ignored
DB_HOST=localhost
DATABASE_URL=mysql://user:pass@host/db?ssl=true   # Values may contain '='
```