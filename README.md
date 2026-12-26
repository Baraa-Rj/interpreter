# A Tiny Language, from Source to Result

**One C file that reads a program, checks its grammar, generates code for a small stack machine and runs it.** A compact way to see every stage of a language in one place.

![Language: C](https://img.shields.io/badge/language-C-A8B9CC?logo=c&logoColor=black)

<table>
<tr><th>Source</th><th>Generated code</th></tr>
<tr><td>

```
VAR x, y;
BEGIN
  x = 5;
  y = x + 3;
  PRINT y
END
$
```

</td><td>

```
0  INS 1    declare x
1  INS 2    declare y
2  LIT 5    push 5
3  STO 1    store in x
4  LOD 1    push x
5  LIT 3    push 3
6  OPR 2    add
7  STO 2    store in y
8  OUT 2    print y
9  OPR 0    stop
```

</td></tr>
</table>

It prints `8`.

## Run it

```bash
git clone https://github.com/Baraa-Rj/interpreter
cd interpreter
gcc code-in-c.c -o interpreter
./interpreter
```

The program is read from `insdt.txt`. The listing and the generated code are written to `outsdt.txt`, and the result is printed on the screen.

## How it works

```mermaid
flowchart LR
    S[insdt.txt] --> L[Scanner<br/>characters to symbols]
    L --> P[Recursive-descent parser<br/>one function per grammar rule]
    P --> C[Instructions]
    C --> M[Stack machine]
    M --> O[Result]
```

The parser produces the code while it parses, with no syntax tree in between. That is why the whole path from text to result fits in one file.

The language has integer variables, assignment, addition, subtraction, parentheses and `PRINT`. Identifiers can be up to 10 characters long, and numbers up to 4 digits.
