<p align="center">
  <img src="assets/golden.png" alt="Golden" width="420">
</p>

<p align="center">
<img src="https://img.shields.io/badge/language-C-blue?style=flat-square" alt="C">
<img src="https://img.shields.io/badge/built%20with-Flex%20%26%20Bison-orange?style=flat-square" alt="Flex and Bison">
<img src="https://img.shields.io/badge/platform-Linux-lightgrey?style=flat-square" alt="Linux">
</p>

# Golden

Not all that glitters is code, but Golden might be.

## Build and run

```bash
make
./build/golden.out examples/example8.au
```

Requires `gcc`, `make`, `flex` and `bison`.

## Syntax

The `//` notes below only explain the code; Golden has no comments yet.

```
int x = 5, y            // types: int, float, string
float f = 2.5
string s = "hello"

x = x + 1               // + - * / ^   (int / int is integer division)
f = sqrt(16) + abs(-3)  // sqrt sin cos tan log abs, constants: pi euler

int v[5]                // fixed-size array, indexes start at 0
v[0] = x

print("text")           // print any expression
print(v[0])
input(x)                // read into a variable

if (x > 3) {            // > < >= <= == !=
    print(x)
} else {
    print(f)
}

while (x < 10) {
    x = x + 1
}
```

Rules: `int` converts to `float` automatically, nothing else converts. Strings cannot be used in arithmetic or comparisons. All variables share one global scope, so declare them outside loops.

## Modules

```
src/
├── parser/
│   ├── golden.l     Lexer (Flex)
│   └── golden.y     Grammar (Bison)
├── ast/
│   ├── ast.h        Node and variable structs
│   └── ast.c        Tree constructors, variable list, eval
└── helper/
    ├── helper.h     Value type and helper prototypes
    └── helper.c     Typed operations
examples/            Sample programs (.au)
Makefile
```

**`golden.l`** reads the source text and splits it into tokens: keywords, numbers, strings, names and operators.

**`golden.y`** checks that the tokens follow the grammar, handles operator precedence, and builds the syntax tree by calling the constructors in `ast.c`.

**`ast.h` / `ast.c`** hold the syntax tree (`Ast` nodes), the list of declared variables (`Vars`), and `eval`, which walks the tree and executes it.

**`helper.h` / `helper.c`** define `Value` (a type tag plus its content) and the functions that apply the type rules: `arith`, `cmp`, `mathfn`, `assignable` and `coerce`.

**`examples/`** has `.au` programs to try the language.

---

<p align="center">Created by Gabriel Dourado.</p>