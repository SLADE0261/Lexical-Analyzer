# LexiScan

A comprehensive C lexical analyzer and syntax error detector for C source code files. LexiScan performs tokenization and identifies common syntax errors in a single pass, providing detailed error reporting with line numbers.

## Overview

LexiScan reads C source code files and performs two critical functions:
1. **Lexical Analysis**: Breaks down source code into tokens (keywords, operators, identifiers, constants, etc.)
2. **Error Detection**: Identifies syntax errors like unclosed strings, mismatched brackets, missing semicolons, and more

The analyzer handles comments, preprocessor directives, and provides comprehensive error messages to help developers quickly locate and fix issues.

## Features

- **Complete Tokenization**: Recognizes keywords, operators, identifiers, constants, and special characters
- **Multi-Error Detection**: Identifies 7+ types of common syntax errors
- **Comment Handling**: Properly processes both single-line (`//`) and multi-line (`/* */`) comments
- **Preprocessor Support**: Skips preprocessor directives during analysis
- **Line-by-Line Processing**: Memory-efficient streaming approach
- **Cross-Platform Line Endings**: Handles both CRLF (Windows) and LF (Unix/Linux) formats
- **Detailed Error Reporting**: Provides error type, line number, and description

## Detected Errors

LexiScan identifies the following syntax errors:

| Error Type | Description | Example |
|------------|-------------|---------|
| **Unclosed String** | String literal missing closing quote | `"Hello World` |
| **Unclosed Character** | Character literal missing closing quote | `'a` |
| **Invalid Character Literal** | Multiple characters or invalid escape sequences | `'abc'`, `'\z'` |
| **Missing Closing Brace** | Unmatched opening `{` | `void func() {` |
| **Missing Closing Parenthesis** | Unmatched opening `(` | `if (x > 5` |
| **Mismatched Bracket** | Unmatched opening `[` | `int arr[10;` |
| **Missing Semicolon** | Statement without terminating `;` | `int x = 5` |

## Token Types

### Keywords (20)
```c
int, float, return, if, else, while, for, do, break, continue,
char, double, void, switch, case, default, const, static, sizeof, struct
```

### Operators
**Single Character**: `+ - * / % = ! < > | & ^`

**Multi-Character**: `== != <= >= && || ++ -- += -= *= /= %= &= |= ^= << >>`

### Special Characters
`, ; { } ( ) [ ]`

### Constants
- **String Literals**: `"Hello, World!"`
- **Character Literals**: `'a'`, `'\n'`, `'\t'`
- **Integers**: `42`, `0`, `123`
- **Floating Point**: `3.14`, `.99`, `10.5`
- **Octal Numbers**: `012`, `0777`

### Identifiers
- Must start with letter (A-Z, a-z) or underscore `_`
- Followed by letters, digits (0-9), or underscores
- Cannot be a keyword
- Examples: `count`, `_temp`, `value123`, `totalSum`

## Prerequisites

- **GCC Compiler** or any C99-compatible compiler
- **Make** (optional, for using Makefile)
- Basic command-line knowledge

## Installation

### Clone the Repository
```bash
git clone https://github.com/yourusername/LexiScan.git
cd LexiScan
```

### Compile the Project

**Option 1: Using GCC directly**
```bash
gcc main.c lexer.c error_det.c -o lexiscan
```

**Option 2: Using Make (if Makefile provided)**
```bash
make
```

**Option 3: Manual Compilation**
```bash
gcc -c main.c -o main.o
gcc -c lexer.c -o lexer.o
gcc -c error_det.c -o error_det.o
gcc main.o lexer.o error_det.o -o lexiscan
```

## Usage

### Basic Syntax
```bash
./lexiscan <filename.c>
```

### Example Usage

**Analyze a C source file:**
```bash
./lexiscan program.c
```

**Sample Output (No Errors):**
```
KEYWORD              : int
IDENTIFIER           : main
SPECIAL_CHARACTER    : (
SPECIAL_CHARACTER    : )
SPECIAL_CHARACTER    : {
KEYWORD              : return
CONSTANT             : 0
SPECIAL_CHARACTER    : ;
SPECIAL_CHARACTER    : }
```

**Sample Output (With Error):**
```
ERROR at line 5: Unclosed string literal
```

## Project Structure

```
LexiScan/
├── main.c              # Main program entry point and orchestration
├── lexer.c             # Lexical analysis implementation
├── lexer.h             # Lexer function declarations and token types
├── error_det.c         # Error detection implementation
├── error_det.h         # Error detection function declarations
└── README.md           # This file
```

## Detailed Component Description

### main.c
- Coordinates the analysis process
- Reads input file line by line
- Integrates error detection and tokenization
- Outputs results to console

### lexer.c / lexer.h
- Implements token recognition logic
- Handles multi-character operators
- Processes string and character literals
- Skips comments during tokenization
- Categorizes tokens into appropriate types

### error_det.c / error_det.h
- Tracks bracket/brace/parenthesis matching
- Validates string and character literals
- Checks for missing semicolons
- Handles multi-line comment tracking
- Removes comments for clean analysis

## Example Workflow

### Test File: `sample.c`
```c
#include <stdio.h>

int main() {
    int x = 10;
    printf("Value: %d\n", x);
    return 0;
}
```

### Running Analysis
```bash
./lexiscan sample.c
```

### Expected Output
```
IDENTIFIER           : int
IDENTIFIER           : main
SPECIAL_CHARACTER    : (
SPECIAL_CHARACTER    : )
SPECIAL_CHARACTER    : {
KEYWORD              : int
IDENTIFIER           : x
OPERATOR             : =
CONSTANT             : 10
SPECIAL_CHARACTER    : ;
IDENTIFIER           : printf
SPECIAL_CHARACTER    : (
CONSTANT             : "Value: %d\n"
SPECIAL_CHARACTER    : ,
IDENTIFIER           : x
SPECIAL_CHARACTER    : )
SPECIAL_CHARACTER    : ;
KEYWORD              : return
CONSTANT             : 0
SPECIAL_CHARACTER    : ;
SPECIAL_CHARACTER    : }
```

## Error Examples

### Example 1: Unclosed String
```c
int main() {
    printf("Hello World;  // Missing closing quote
    return 0;
}
```
**Output**: `ERROR at line 2: Unclosed string literal`

### Example 2: Missing Semicolon
```c
int main() {
    int x = 5  // Missing semicolon
    return 0;
}
```
**Output**: `ERROR at line 2: Missing semicolon ';' at end of statement`

### Example 3: Mismatched Braces
```c
int main() {
    if (x > 0) {
        printf("Positive");
    // Missing closing brace for main
}
```
**Output**: `ERROR at end of file: Missing 1 closing brace(s) '}'`

### Example 4: Invalid Character Literal
```c
int main() {
    char c = 'ab';  // Too many characters
    return 0;
}
```
**Output**: `ERROR at line 2: Invalid character literal - too many characters`

## Technical Implementation Details

### Comment Handling
- **Single-line comments** (`//`): Ignored from `//` to end of line
- **Multi-line comments** (`/* */`): Tracked across multiple lines
- Comments within strings are preserved

### Preprocessor Handling
- Lines starting with `#` are skipped during error checking
- Includes, defines, and macros are not analyzed

### Escape Sequence Support
Valid escape sequences in character literals:
- `\n` - Newline
- `\t` - Tab
- `\r` - Carriage return
- `\b` - Backspace
- `\f` - Form feed
- `\a` - Alert (bell)
- `\v` - Vertical tab
- `\\` - Backslash
- `\'` - Single quote
- `\"` - Double quote
- `\0` - Null character

### Bracket Matching Algorithm
- Maintains counters for `{}`, `()`, and `[]`
- Increments on opening bracket
- Decrements on closing bracket
- Reports error if counter goes negative (extra closing bracket)
- Reports error if counter is positive at EOF (missing closing bracket)

## Limitations

1. **Single File Analysis**: Analyzes one file at a time
2. **No Semantic Analysis**: Only checks syntax, not logic
3. **BMP Format Only**: Currently optimized for C source files
4. **Limited Preprocessor Support**: Skips preprocessor directives entirely
5. **No Type Checking**: Does not validate variable types or declarations

## Common Issues and Solutions

| Issue | Possible Cause | Solution |
|-------|---------------|----------|
| Compilation error | Missing source files | Ensure all .c and .h files are in directory |
| "Could not open file" | Wrong file path | Check file path and permissions |
| No output | Empty file | Verify the input file has content |
| Incorrect error line | CRLF issues | The analyzer handles both formats automatically |

## Future Enhancements

- [ ] Symbol table generation
- [ ] Syntax tree construction
- [ ] Semantic analysis support
- [ ] Multiple file analysis
- [ ] Configuration file for custom keywords/operators
- [ ] JSON/XML output format option
- [ ] Integration with IDE plugins
- [ ] Warning levels (errors vs warnings)
- [ ] Code metrics (lines of code, complexity)
- [ ] Preprocessor macro expansion

## Contributing

Contributions are welcome! Please follow these guidelines:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Code Style
- Follow K&R C coding style
- Use meaningful variable names
- Comment complex logic
- Keep functions focused and concise

## Testing

Create test files in a `tests/` directory:

```bash
# Test successful analysis
./lexiscan tests/valid_program.c

# Test error detection
./lexiscan tests/unclosed_string.c
./lexiscan tests/missing_semicolon.c
./lexiscan tests/mismatched_braces.c
```

## License

This project is open source and available under the [MIT License](LICENSE).

## Author

**Krishnakant C. Pore**

## Acknowledgments

- Compiler Design principles and techniques
- Dragon Book (Compilers: Principles, Techniques, and Tools)
- C programming community
- Open source lexer implementations for reference

## References

- [Lexical Analysis - Wikipedia](https://en.wikipedia.org/wiki/Lexical_analysis)
- [C Language Specification](https://www.open-std.org/jtc1/sc22/wg14/)
- Aho, A.V., Sethi, R., & Ullman, J.D. (2006). Compilers: Principles, Techniques, and Tools

---

**⭐ If you find this project useful, please consider giving it a star on GitHub!**

**📧 Questions or suggestions? Feel free to open an issue or submit a pull request.**