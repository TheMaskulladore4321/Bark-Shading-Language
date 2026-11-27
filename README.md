# Bark — a small shader language and GLSL transpiler

Bark is a compact shader-oriented language prototype written in C++. It implements a hand-written lexer, recursive-descent parser, AST and GLSL code generator. A Bark source file declares shader interfaces and vertex/fragment blocks; the compiler emits GLSL 330 source for both stages.

> **Scope:** Bark is an educational language/transpiler prototype, not a production shading language. It deliberately supports a small expression and statement subset and delegates final shader validation to the GLSL driver.

## Features
- Hand-written tokenizer with line/column diagnostics, comments and numeric literal validation.
- Recursive-descent parser with operator precedence, function calls, member/swizzle access and assignments.
- AST nodes with RAII ownership (`std::unique_ptr`).
- GLSL 330 generation for vertex and fragment stages.
- Interface mapping for `uniform`, `input`, `output` and `varying` declarations.
- Portable CMake build, sample programs and pipeline smoke test.
- Optional Raylib viewer for generated shader files.

## Build the compiler
Requirements: C++17 compiler, CMake 3.16+, Python 3 (for the test).

```bash
cmake -S . -B build
cmake --build build --config Release
```

Compile an example:
```bash
./build/barkc examples/triangle.bark -o build
```
On Windows, the executable is typically `build/Release/barkc.exe` with Visual Studio, or `build/barkc.exe` with a single-configuration generator. The compiler writes `vertex.glsl` and `fragment.glsl`. Use `--tokens` to print the token stream or `--help` for usage.

## Run the Raylib demo (optional)
Install Raylib and make its CMake package discoverable, then configure with:
```bash
cmake -S . -B build-raylib -DBARK_BUILD_RAYLIB_DEMO=ON
cmake --build build-raylib --config Release
```
First compile a Bark file with `-o build`, then run `bark-raylib` from the repository root. Raylib is optional and is not required to build or test the compiler.

## Tests
```bash
ctest --test-dir build --output-on-failure
```
The smoke test compiles a sample, checks emitted stage interfaces and expressions, and verifies that a missing statement terminator is rejected.

## Layout
```text
ast.h                 AST node definitions and ownership
lexer.*               Tokenizer and source diagnostics
parser.*              Recursive-descent parser
token.*               Token definitions and keyword mapping
codegen.*             GLSL 330 source generation
main.cpp              barkc command-line compiler
raylib_runner.cpp     Optional Raylib shader viewer
examples/             Bark source examples
tests/                Pipeline smoke test
LANGUAGE.md           Reconstructed grammar and interface mapping
```

## Limitations
- No semantic/type checking, symbol resolution or interface validation.
- No control flow, user-defined functions, structs, arrays or preprocessor support.
- No automatic GLSL version negotiation or platform-specific shader adaptation.
- Generated shaders must satisfy the target graphics API's requirements (for example, vertex attributes and uniforms).

See [LANGUAGE.md](LANGUAGE.md) for the implemented grammar and interface mapping.
