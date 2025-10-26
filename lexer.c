#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "lexer.h"

static const char *keywords[MAX_KEYWORDS] = { "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue", "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"};

static const char *operators[] = { "==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<", ">>", "+", "-", "*", "/", "%", "=", "!", "<", ">", "|", "&", "^"};
static const char *specialCharacters = ",;{}()[]";

FILE *fptr = NULL;
char *current_line = NULL;
int current_line_pos = 0;
int current_line_number = 0;
static int in_multiline_comment = 0; // Track multi-line comments across lines

int initializeLexer(const char *filename)
{
    fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf("Error: Could not open the file for lexing\n");
        return 0;
    }

    current_line = NULL;
    current_line_pos = 0;
    current_line_number = 0;
    in_multiline_comment = 0;

    return 1;
}

// Function to skip comments and preprocessors in the current line
void skipCommentsAndPreprocessors()
{
    // Skip preprocessor directives
    if (current_line_pos < strlen(current_line) && current_line[current_line_pos] == '#')
    {
        // Skip entire line for preprocessor
        current_line_pos = strlen(current_line);
        return;
    }

    // Handle multi-line comments
    while (current_line_pos < strlen(current_line))
    {
        // If we're in a multi-line comment, look for end
        if (in_multiline_comment)
        {
            if (current_line_pos < strlen(current_line) - 1 && current_line[current_line_pos] == '*' && current_line[current_line_pos + 1] == '/')
            {
                in_multiline_comment = 0;
                current_line_pos += 2; // Skip */
            }
            else
            {
                current_line_pos++;
            }
        }
        // If not in multi-line comment, check for comment starts
        else
        {
            // Check for single-line comment
            if (current_line_pos < strlen(current_line) - 1 && current_line[current_line_pos] == '/' && current_line[current_line_pos + 1] == '/')
            {
                // Skip rest of line
                current_line_pos = strlen(current_line);
                break;
            }
            // Check for multi-line comment start
            else if (current_line_pos < strlen(current_line) - 1 && current_line[current_line_pos] == '/' && current_line[current_line_pos + 1] == '*')
            {
                in_multiline_comment = 1;
                current_line_pos += 2; // Skip /*
            }
            else
            {
                break; // No comment found, exit loop
            }
        }
    }
}

Token getNextToken()
{
    Token token_i;
    char ch;
    int i = 0;

    // Initialize token
    token_i.lexeme[0] = '\0';
    token_i.line_number = current_line_number;

    // If we've reached the end of current line or don't have a line, we're done with this line
    if (current_line == NULL || current_line[current_line_pos] == '\0' || current_line[current_line_pos] == '\n')
    {
        token_i.type = END_OF_FILE;
        return token_i;
    }

    while (1)
    {
        // Skip whitespace (including \r for CRLF handling)
        while (current_line_pos < strlen(current_line) && (isspace(current_line[current_line_pos]) || current_line[current_line_pos] == '\r') && current_line[current_line_pos] != '\n')
        {
            current_line_pos++;
        }

        // Skip comments and preprocessors
        skipCommentsAndPreprocessors();

        // Check if we've reached end of line after skipping
        if (current_line_pos >= strlen(current_line) || current_line[current_line_pos] == '\0' || current_line[current_line_pos] == '\n')
        {
            token_i.type = END_OF_FILE;
            return token_i;
        }

        // If we're still in a multi-line comment, continue to next iteration
        if (in_multiline_comment)
        {
            token_i.type = END_OF_FILE;
            return token_i;
        }

        // If we reach here, we have a valid character to process
        break;
    }

    ch = current_line[current_line_pos];
    current_line_pos++;

    // Handle string literals
    if (ch == '\"')
    {
        token_i.lexeme[i++] = ch;
        while (current_line_pos < strlen(current_line) && current_line[current_line_pos] != '\"' && current_line[current_line_pos] != '\n')
        {
            token_i.lexeme[i++] = current_line[current_line_pos];
            current_line_pos++;
        }
        if (current_line_pos < strlen(current_line) && current_line[current_line_pos] == '\"')
        {
            token_i.lexeme[i++] = current_line[current_line_pos];
            current_line_pos++;
        }
        token_i.lexeme[i] = '\0';
        categorizeToken(&token_i);
        return token_i;
    }

    // Handle character literals
    if (ch == '\'')
    {
        token_i.lexeme[i++] = ch;
        while (current_line_pos < strlen(current_line) && current_line[current_line_pos] != '\'' && current_line[current_line_pos] != '\n')
        {
            token_i.lexeme[i++] = current_line[current_line_pos];
            current_line_pos++;
        }
        if (current_line_pos < strlen(current_line) && current_line[current_line_pos] == '\'')
        {
            token_i.lexeme[i++] = current_line[current_line_pos];
            current_line_pos++;
        }
        token_i.lexeme[i] = '\0';
        categorizeToken(&token_i);
        return token_i;
    }

    // Handle special characters
    if (strchr(specialCharacters, ch) != NULL)
    {
        token_i.lexeme[0] = ch;
        token_i.lexeme[1] = '\0';
        categorizeToken(&token_i);
        return token_i;
    }

    // Handle operators (check for multi-character operators first)
    if (strchr("+-*/%=!<>|&^", ch) != NULL)
    {
        token_i.lexeme[i++] = ch;

        // Check for two-character operators
        if (current_line_pos < strlen(current_line))
        {
            char ch2 = current_line[current_line_pos];
            char temp_op[3];
            temp_op[0] = ch;
            temp_op[1] = ch2;
            temp_op[2] = '\0';

            // Check if this is a valid multi-char operator
            int is_valid = 0;
            int num_operators = sizeof(operators) / sizeof(operators[0]);
            for (int j = 0; j < num_operators; j++)
            {
                if (strcmp(temp_op, operators[j]) == 0)
                {
                    is_valid = 1;
                    break;
                }
            }

            if (is_valid)
            {
                token_i.lexeme[i++] = ch2;
                current_line_pos++;
            }
        }

        token_i.lexeme[i] = '\0';
        categorizeToken(&token_i);
        return token_i;
    }

    // Handle numbers (integers and floats)
    if (isdigit(ch) || ch == '.')
    {
        int dotSeen = (ch == '.');
        token_i.lexeme[i++] = ch;

        while (current_line_pos < strlen(current_line))
        {
            ch = current_line[current_line_pos];
            if (isdigit(ch))
            {
                token_i.lexeme[i++] = ch;
                current_line_pos++;
            }
            else if (ch == '.' && !dotSeen)
            {
                token_i.lexeme[i++] = ch;
                current_line_pos++;
                dotSeen = 1;
            }
            else
            {
                break;
            }
        }

        token_i.lexeme[i] = '\0';
        categorizeToken(&token_i);
        return token_i;
    }

    // Handle identifiers and keywords
    if (isalpha(ch) || ch == '_')
    {
        token_i.lexeme[i++] = ch;

        while (current_line_pos < strlen(current_line))
        {
            ch = current_line[current_line_pos];
            if (isalnum(ch) || ch == '_')
            {
                token_i.lexeme[i++] = ch;
                current_line_pos++;
            }
            else
            {
                break;
            }
        }

        token_i.lexeme[i] = '\0';
        categorizeToken(&token_i);
        return token_i;
    }

    // Handle any other single character (but skip \r characters)
    if (ch == '\r')
    {
        // Skip carriage return and try to get next token
        return getNextToken();
    }

    token_i.lexeme[0] = ch;
    token_i.lexeme[1] = '\0';
    categorizeToken(&token_i);
    return token_i;
}

void categorizeToken(Token *token)
{
    if ((isKeyword(token->lexeme)) == 1)
        token->type = KEYWORD;
    else if ((isOperator(token->lexeme)) == 1)
        token->type = OPERATOR;
    else if ((isSpecialCharacter(token->lexeme[0])) == 1)
        token->type = SPECIAL_CHARACTER;
    else if ((isConstant(token->lexeme)) == 1)
        token->type = CONSTANT;
    else if ((isIdentifier(token->lexeme)) == 1)
        token->type = IDENTIFIER;
    else
        token->type = UNKNOWN;
}

int isKeyword(const char *str)
{
    for (int i = 0; i < MAX_KEYWORDS; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int isOperator(const char *str)
{
    int num_operators = sizeof(operators) / sizeof(operators[0]);
    for (int i = 0; i < num_operators; i++)
    {
        if (strcmp(str, operators[i]) == 0)
            return 1;
    }
    return 0;
}

int isSpecialCharacter(char ch)
{
    if (strchr(specialCharacters, ch) != NULL)
        return 1;
    else
        return 0;
}

int isConstant(const char *str)
{
    if (str[0] == '\"')
        return 1;
    else if (str[0] == '\'')
        return 1;
    else if (('0' <= str[0]) && (str[0] <= '9'))
        return 1;
    else
        return 0;
}

int isIdentifier(const char *str)
{
    if (str == NULL || str[0] == '\0')
        return 0;

    // Rule 1: First character must be a letter or underscore
    if (!(isalpha(str[0]) || str[0] == '_'))
        return 0;

    // Rule 2: Remaining characters must be letters, digits, or underscores
    for (int i = 1; str[i] != '\0'; i++)
    {
        if (!(isalnum(str[i]) || str[i] == '_'))
            return 0;
    }

    // Rule 3: Must not be a keyword
    if (isKeyword(str))
        return 0;

    return 1;
}