/*
———————————————————————————————————————————————————————————————————————
Project: C Lexical Analyzer and Error Detector
Author : Krishnakant C. Pore
Date   : [Current Date]
Language: C
Description:
  This C program performs lexical analysis on C source code files and detects
  common syntax errors. It reads C source files line by line, identifies tokens
  (keywords, operators, identifiers, constants, etc.), and checks for various
  syntax errors like missing semicolons, unclosed strings, mismatched brackets, etc.
  The program combines both lexical analysis and error detection in a single pass.

Features:
  - Tokenizes C source code into different token types (keywords, operators, identifiers, etc.)
  - Detects and reports syntax errors with line numbers
  - Handles single-line (//) and multi-line (/ * * /) comments
  - Skips preprocessor directives during error checking
  - Validates character literals and string literals
  - Tracks bracket, brace, and parenthesis matching

Sample User Inputs:
  ./lexer program.c
    → Analyzes program.c, reports any errors found, and displays tokens if no errors

File Info:
  - Input: C source code files (.c files)
  - Output: Error messages (if any) and token classification
  - Processes files line by line for memory efficiency
  - Handles CRLF and LF line endings

Errors Processed:
        - Unclosed string literal: "Hello
        - Unclosed character literal: 'a
        - Missing closing brace }
        - Missing closing parenthesis )
        - Mismatched brackets ]
        - Missing semicolon ;
        - Invalid character literals: 'ab', '' (escape sequences '\n', '\t' are valid)

Lexical Rules Implemented:
        Keywords:
        - "int", "float", "return", "if", "else", "while", "for", "do", "break",
        "continue", "char", "double", "void", "switch", "case", "default",
        "const", "static", "sizeof", "struct"

        Operators:
        - Single character: + - * / % = ! < > | &
        - Two character: "==", "!=", "<=", ">=", "&&", "||", "++", "--",
        "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<", ">>"

        Special Characters:
        - , ; { } ( ) [ ]

        Constants:
        - String literals: "Hello world"
        - Character literals: 'm', '\n', '\t'
        - Integers: 10
        - Floating points: 10.99, .99
        - Octal numbers: 012

        Identifiers:
        - Must start with a letter (A-Z or a-z) or underscore _
        - Followed by letters, digits (0-9), or underscores
        - Cannot be a keyword
        - No special characters allowed
        - Examples: x, total_sum, _hello, marks1

        Comments:
        - Single-line comments: // example comment
        - Multi-line comments: / * example comment * /

———————————————————————————————————————————————————————————————————————
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lexer.h"
#include "error_det.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Initialize error detector
    if (initializeErrorDetector(argv[1]) == 0)
    {
        return 1;
    }

    // Initialize lexer
    if (initializeLexer(argv[1]) == 0)
    {
        return 1;
    }

    char *line;
    int line_number = 0;

    // Process file line by line
    while ((line = getNextLine()) != NULL)
    {
        line_number++;

        // Check for errors in the current line
        Error error = checkLineForErrors(line, line_number);

        if (error.type != NO_ERROR)
        {
            printf("ERROR at line %d: %s\n", error.line_number, error.description);
            return 0;
        }

        // Set current line for lexer
        extern char *current_line;
        extern int current_line_pos;
        extern int current_line_number;

        if (current_line != NULL)
            free(current_line);

        current_line = malloc(strlen(line) + 1);
        strcpy(current_line, line); // copying line from gerNextLine to current_line
        current_line_pos = 0;
        current_line_number = line_number;

        // Tokenize the line
        Token token;
        int token_count = 0;

        while ((token = getNextToken()).type != END_OF_FILE)
        {
            char type[100];

            switch (token.type)
            {
            case KEYWORD:
                strcpy(type, "KEYWORD");
                break;
            case OPERATOR:
                strcpy(type, "OPERATOR");
                break;
            case SPECIAL_CHARACTER:
                strcpy(type, "SPECIAL_CHARACTER");
                break;
            case CONSTANT:
                strcpy(type, "CONSTANT");
                break;
            case IDENTIFIER:
                strcpy(type, "IDENTIFIER");
                break;
            case UNKNOWN:
                strcpy(type, "UNKNOWN");
                break;
            default:
                strcpy(type, "UNDEFINED");
                break;
            }

            // printf("    %-20s : %s\n", type, token.lexeme);
            printf("%-20s : %s\n", type, token.lexeme);
            token_count++;
        }
    }

    // Check for final brace count after processing all lines
    Error final_error = checkFinalBraceCount(line_number);
    if (final_error.type != NO_ERROR)
    {
        printf("ERROR at end of file: %s\n", final_error.description);
        return 0;
    }

    return 0;
}