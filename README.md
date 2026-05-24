# TinyLang Compiler

A simple compiler for TinyLang, a minimal language that supports integer variables and basic arithmetic.

## Grammar

```
program    -> statement*
statement  -> var_decl | print_stmt
var_decl   -> "var" IDENT "=" expr ";"
print_stmt -> "print" expr ";"
expr       -> term (("+" | "-") term)*
term       -> factor (("*" | "/") factor)*
factor     -> NUMBER | IDENT | "(" expr ")"
```

## Building and Running

1. Build the compiler:
   ```bash
   make
   ```

2. Compile a TinyLang program:
   ```bash
   ./tiny test.tiny > test.s
   gcc -no-pie test.s -o test
   ```

3. Run the compiled program:
   ```bash
   ./test
   ```
