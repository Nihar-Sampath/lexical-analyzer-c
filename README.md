# Lexical Analyzer in C

A lightweight lexical analyzer written in C that reads `.c` source files, strips comments and whitespace, and prints a structured stream of classified tokens (keywords, identifiers, literals, operators, delimiters, and preprocessor directives) with basic lexical error detection.

## Features
* **37 Token Types:** Classifies C lexemes across 7 categories:
  * **Words (2):** `KEYWORD` (matched against all 32 standard C keywords) and `IDENTIFIER`.
  * **Numbers (2):** `INTEGER` and `FLOAT` (supports decimal points, `e`/`E` exponents with optional signs, and `f`/`F` suffixes).
  * **Operators (20):** Arithmetic (`+`, `-`, `*`, `/`, `%`, `++`, `--`), relational (`==`, `!=`, `<`, `>`, `<=`, `>=`), logical (`&&`, `||`, `!`), bitwise (`&`, `|`, `^`), and assignment (`=`).
  * **Delimiters (8):** `(`, `)`, `{`, `}`, `[`, `]`, `;`, `,`.
  * **Literals (2):** `STRING` and `CHARACTER` (with escape sequence handling).
  * **Preprocessor Directives (2):** `PRE_INCLUDE` (`#include`) and `PRE_DEFINE` (`#define`).
  * **End of File (1):** `TOKEN_EOF`.
* **Single-Character Lookahead:** Uses `fgetc` and `ungetc` to distinguish multi-character operators (`==`, `!=`, `<=`, `>=`, `++`, `--`, `&&`, `||`), comments (`//`, `/* ... */`), and numeric/word boundaries.
* **Comment & Whitespace Stripping:** Automatically skips spaces, tabs, newlines, single-line comments (`//`), and multi-line block comments (`/* ... */`).
* **Lexical Error Detection:** Halts execution with descriptive error messages for invalid CLI arguments, non-`.c` input files, file open failures, unterminated comments/strings/character literals, and unrecognized characters.

## Project Structure
* `main.c` — Validates command-line arguments (`argc == 2` and `.c` file extension) and invokes `do_analysis`.
* `my_lexical_analyzer.h` — Declares `Status`, the 37-value `TokenType` enum, the `Token` struct, and core function prototypes.
* `my_lexical_analyzer.c` — Implements the character-by-character scanner (`do_analysis`), keyword lookup table (`is_keyword`), and formatted terminal output (`print_token`, `print_word`, `token_name`).
* `Makefile` — Builds the `lexical_analyzer` executable and provides a `clean` target.
* `example.c` — Sample C source file for testing the analyzer.
* `assets/` — Contains the architecture flowcharts, terminal previews, and presentation deck.

## How to Compile & Run
Make sure you have `gcc` and `make` installed (Linux, macOS, or Windows with MinGW/WSL):

```bash
make
./lexical_analyzer example.c
```

To remove compiled object files and the binary:

```bash
make clean
```

## Program Flow & Architecture

📄 **[View Full Presentation Deck (PDF)](assets/Presentation.pdf)**

### 1. Overview & Token Classification
![Overview](assets/slide_1.png)
![Token Types](assets/slide_2.png)

### 2. Main Loop, Comment Handling & Lookahead
![Main Execution Loop](assets/slide_3.png)
![Comments, Strings, and Characters](assets/slide_4.png)
![Lookahead and Keywords](assets/slide_5.png)

### 3. Code Architecture & Error Handling
![Files and Functions](assets/slide_6.png)
![Example Run and Error Cases](assets/slide_7.png)

## Future Upgrades
![Where It Fits and What's Next](assets/slide_8.png)

* Fix line and column tracking edge cases during lookahead, comment skipping, and error reporting.
* Flag unclosed double-quoted string literals at the end of a line instead of spanning across newlines.
* Expand C token coverage to support `?`, `:`, `.`, `~`, compound assignments (`+=`, `-=`, etc.), bit shifts (`<<`, `>>`), and hexadecimal (`0x`) / octal literals.
* Store scanned tokens dynamically in the defined `Token` struct array/list to feed into a parser front end.
