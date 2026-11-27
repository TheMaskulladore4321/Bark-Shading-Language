# Bark language (reconstructed specification)

This document describes the implemented subset. Bark is a compact shader-oriented language transpiled to GLSL 330; it is not intended to replace GLSL.

## Top-level structure
A program contains global interface declarations and exactly one `vertex` and one `fragment` block. Global declarations use `uniform`, `input`, `output`, or `varying` followed by a type and identifier. A trailing semicolon is accepted but optional, preserving the compact style of the original prototype.

## Types
Local variables support `float`, `int`, `bool`, `vec2`, `vec3`, and `vec4`. Interface declarations also pass through an identifier as a GLSL type, allowing declarations such as `uniform mat4 mvp;`.

## Grammar (EBNF)
```ebnf
program        = { declaration }, vertex_block, fragment_block ;
declaration    = qualifier, interface_type, identifier, [ ";" ] ;
qualifier      = "uniform" | "input" | "output" | "varying" ;
type           = "float" | "int" | "bool" | "vec2" | "vec3" | "vec4" ;
interface_type = type | identifier ;
vertex_block   = "vertex", "{", { statement }, "}" ;
fragment_block = "fragment", "{", { statement }, "}" ;
statement      = variable_decl | assignment ;
variable_decl  = type, identifier, "=", expression, [ ";" ] ;
assignment     = assignable, "=", expression, [ ";" ] ;
assignable     = identifier, { ".", identifier } ;
expression     = logical_or ;
logical_or     = logical_and, { "||", logical_and } ;
logical_and    = equality, { "&&", equality } ;
equality       = comparison, { ("==" | "!="), comparison } ;
comparison     = addition, { ("<" | "<=" | ">" | ">="), addition } ;
addition       = multiplication, { ("+" | "-"), multiplication } ;
multiplication = unary, { ("*" | "/"), unary } ;
unary          = [ "-" | "!" ], postfix ;
postfix        = primary, { ".", identifier } ;
primary        = number | identifier | type | call | "(", expression, ")" ;
call           = (identifier | type), "(", [ expression, { ",", expression } ], ")" ;
```

Whitespace, `//` line comments and `/* ... */` block comments are ignored. Numeric literals support decimal fractions and scientific notation. `true` and `false` pass through as identifier-like literals; the compiler does not perform semantic or type checking.

## Interface mapping
| Bark declaration | Vertex GLSL | Fragment GLSL |
|---|---|---|
| `uniform T x;` | `uniform T x;` | `uniform T x;` |
| `input T x;` | `in T x;` | omitted |
| `output T x;` | omitted | `out T x;` |
| `varying T x;` | `out T x;` | `in T x;` |

The compiler does not infer interfaces, validate stage-specific built-ins, or type-check expressions. Those remain GLSL compiler responsibilities.
