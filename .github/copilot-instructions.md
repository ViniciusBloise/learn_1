# Copilot Instructions - C++ Learning Project

## Project Overview
This is a C++ learning project for exploring fundamental and advanced C++ concepts.

## Development Environment
- **Language**: C++20
- **Compiler**: g++ (GNU C++ Compiler)
- **Build System**: Direct compilation (CMake can be added later if needed)

## Coding Conventions
### File Organization
- Header files: `.h` or `.hpp`
- Implementation files: `.cpp`
- Place header guards or `#pragma once` in headers

### Naming Conventions
- Update with your preferred style as code develops
- Classes: `PascalCase` or `snake_case`
- Functions: `camelCase` or `snake_case`
- Variables: `camelCase` or `snake_case`
- Constants: `UPPER_CASE` or `kCamelCase`

### Code Style
- Indentation: spaces or tabs (specify preference)
- Braces: K&R, Allman, or other style
- Include guards: `#pragma once` vs traditional guards

## Build & Run
```bash
# Compile a single file
g++ -std=c++20 -Wall -Wextra main.cpp -o program

# Compile with debugging symbols
g++ -std=c++20 -Wall -Wextra -g main.cpp -o program

# Run the program
./program
```

## Key Patterns to Follow
- Memory management: RAII, smart pointers (`std::unique_ptr`, `std::shared_ptr`)
- Error handling: Exceptions with clear error messages
- C++20 features: Explore concepts, ranges, modules, coroutines as you learn
- Documentation: Inline comments explaining "why" not "what"

## Dependencies
List external libraries and dependencies as you add them.

---
*Note: Update this file as the project evolves with actual conventions and patterns used.*
