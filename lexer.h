#ifndef LEXER_H
#define LEXER_H

#define MAX_KEYWORDS 20
#define MAX_TOKEN_SIZE 100
#define NUM_OPERATORS (sizeof(operators) / sizeof(operators[0]))

typedef enum
{
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    IDENTIFIER,
    // PREPROCESSOR,
    UNKNOWN,
    END_OF_FILE
} TokenType;

typedef struct
{
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
    int line_number; // Added line number tracking
} Token;

// Global variables
extern FILE *fptr;
extern char *current_line;
extern int current_line_pos;
extern int current_line_number;

// Function declarations
int initializeLexer(const char *filename);
Token getNextToken();
void categorizeToken(Token *token);
int isKeyword(const char *str);
int isOperator(const char *str);
int isSpecialCharacter(char ch);
int isConstant(const char *str);
int isIdentifier(const char *str);
int isPreprocessor(const char *str);

#endif