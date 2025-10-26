#ifndef ERROR_DET_H
#define ERROR_DET_H

#include <stdio.h>

// Error types
typedef enum
{
    NO_ERROR,
    UNCLOSED_STRING,
    UNCLOSED_CHAR,
    MISSING_CLOSING_BRACE,
    MISSING_CLOSING_PAREN,
    MISMATCHED_BRACKET,
    MISSING_SEMICOLON,
    INVALID_CHAR_LITERAL
} ErrorType;

// Error structure
typedef struct
{
    ErrorType type;
    int line_number;
    char description[200];
} Error;

// Global file pointer for error detection
extern FILE *error_fptr;

// Function declarations
int initializeErrorDetector(const char *filename);
Error checkLineForErrors(char *line, int line_number);
Error checkFinalBraceCount(int final_line_number);  // New function
char *getNextLine();
int isControlKeyword(const char *token);
int validateCharLiteral(const char *char_literal, int line_number, Error *error);

// Functions for comment and preprocessor handling
int isPreprocessorLine(const char *line);
int isCommentLine(const char *line);
char *removeComments(char *line);

#endif