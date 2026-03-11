# s21_containers

Custom C++20 implementation of the main STL container classes inside the `s21` namespace.

## Status

| Container   | Header         | Status        |
|-------------|----------------|---------------|
| `list`      | `s21_list.h`   | ✅ Implemented |
| `vector`    | `s21_vector.h` | ✅ Implemented |
| `array`     | —              | 🔲 Planned     |
| `map`       | —              | 🔲 Planned     |
| `multiset`  | —              | 🔲 Planned     |
| `queue`     | —              | 🔲 Planned     |
| `set`       | —              | 🔲 Planned     |
| `stack`     | —              | 🔲 Planned     |

## Requirements

- C++20-compatible compiler (g++ / clang++)
- [Google Test](https://github.com/google/googletest) (`libgtest-dev`)

Install on Debian/Ubuntu:
```bash
sudo apt install libgtest-dev
```

## Build & Test

Run all tests:
```bash
make
```

Run tests for a single container:
```bash
make test_list
make test_vector
```

Check code style (Google style, lint only):
```bash
make clang
```

Apply auto-formatting:
```bash
make clang_fix
```

Clean build artefacts:
```bash
make clean
```

## Usage

Headers are self-contained — just include the one you need:

```cpp
#include "s21_list.h"
#include "s21_vector.h"

int main() {
    s21::list<int>   lst = {1, 2, 3};
    s21::vector<int> vec = {4, 5, 6};
}
```
