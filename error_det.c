#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "error_det.h"

FILE *error_fptr = NULL;
static int brace_count = 0;          // Track { }
static int paren_count = 0;          // Track ( )
static int bracket_count = 0;        // Track [ ]
static int in_multiline_comment = 0; // Track multi-line comments across lines

int initializeErrorDetector(const char *filename)
{
    error_fptr = fopen(filename, "r");
    if (error_fptr == NULL)
    {
        printf("Error: Could not open file for error detection\n");
        return 0;
    }

    // Reset counters
    brace_count = 0;
    paren_count = 0;
    bracket_count = 0;
    in_multiline_comment = 0;

    return 1;
}

char *getNextLine()
{
    static char line[1000];

    if (error_fptr == NULL || feof(error_fptr))
        return NULL;

    if (fgets(line, sizeof(line), error_fptr) != NULL) // automatically null terminated
        return line;

    return NULL;
}

// Function to check for unmatched braces at end of file
Error checkFinalBraceCount(int final_line_number)
{
    Error error;
    error.type = NO_ERROR;
    error.line_number = final_line_number;
    strcpy(error.description, "No error");

    if (brace_count > 0)
    {
        error.type = MISSING_CLOSING_BRACE;
        error.line_number = final_line_number;
        snprintf(error.description, sizeof(error.description), "Missing %d closing brace(s) '}'", brace_count);
    }
    else if (brace_count < 0)
    {
        error.type = MISSING_CLOSING_BRACE;
        error.line_number = final_line_number;
        snprintf(error.description, sizeof(error.description), "Extra %d closing brace(s) '}'", -brace_count);
    }

    return error;
}

// Function to check if line ends with closing parenthesis followed by opening brace
int isStatementWithBrace(const char *line)
{
    if (line == NULL || strlen(line) == 0)
    {
        return 0;
    }

    // Remove comments from the line first
    char *cleaned_line = removeComments((char*)line);
    int len = strlen(cleaned_line);
    
    // Find the last non-whitespace character
    int last_char_pos = -1;
    for (int i = len - 1; i >= 0; i--)
    {
        if (!isspace(cleaned_line[i]))
        {
            last_char_pos = i;
            break;
        }
    }
    
    // If last character is not ')', return 0
    if (last_char_pos == -1 || cleaned_line[last_char_pos] != ')')
    {
        return 0;
    }
    
    // Save current file position
    long current_pos = ftell(error_fptr);
    
    // Look for opening brace on the same line after the closing parenthesis
    for (int i = last_char_pos + 1; i < len; i++)
    {
        if (!isspace(cleaned_line[i]))
        {
            if (cleaned_line[i] == '{')
            {
                return 1; // Found opening brace on same line
            }
            else
            {
                return 0; // Found other non-whitespace character
            }
        }
    }
    
    // Check next line for opening brace
    char next_line[1000];
    if (fgets(next_line, sizeof(next_line), error_fptr) != NULL)
    {
        // Remove comments from next line
        char *cleaned_next = removeComments(next_line);
        
        // Check if first non-whitespace character is '{'
        for (int i = 0; i < strlen(cleaned_next); i++)
        {
            if (!isspace(cleaned_next[i]))
            {
                // Restore file position
                fseek(error_fptr, current_pos, SEEK_SET);
                
                if (cleaned_next[i] == '{')
                    return 1; // Found opening brace on next line
                else
                    return 0; // Found other character
            }
        }
        
        // Restore file position
        fseek(error_fptr, current_pos, SEEK_SET);
        return 0; // No non-whitespace character found
    }
    
    // Restore file position if we couldn't read next line
    fseek(error_fptr, current_pos, SEEK_SET);
    return 0;
}

char *removeComments(char *line)
{
    static char cleaned_line[1000];
    int i = 0, j = 0;
    int len = strlen(line);
    int in_string = 0;
    int in_char = 0;

    while (i < len)
    {
        // Handle escape sequences first (before checking for quotes)
        if ((in_string || in_char) && line[i] == '\\' && i + 1 < len)
        {
            // Copy the backslash and the next character
            cleaned_line[j++] = line[i++];
            if (i < len)
            {
                cleaned_line[j++] = line[i++];
            }
            continue;
        }
        
        // Handle string literals
        if (line[i] == '\"' && !in_char && !in_multiline_comment)
        {
            in_string = !in_string;
            cleaned_line[j++] = line[i++];
        }
        // Handle character literals
        else if (line[i] == '\'' && !in_string && !in_multiline_comment)
        {
            in_char = !in_char;
            cleaned_line[j++] = line[i++];
        }
        // Handle multi-line comment end
        else if (in_multiline_comment && i < len - 1 && line[i] == '*' && line[i + 1] == '/')
        {
            in_multiline_comment = 0;
            i += 2; // Skip */
        }
        // Handle multi-line comment start
        else if (!in_string && !in_char && !in_multiline_comment && i < len - 1 && line[i] == '/' && line[i + 1] == '*')
        {
            in_multiline_comment = 1;
            i += 2; // Skip /*
        }
        // Handle single-line comment
        else if (!in_string && !in_char && !in_multiline_comment && i < len - 1 && line[i] == '/' && line[i + 1] == '/')
        {
            // Skip rest of the line
            break;
        }
        // Copy character if not in comment
        else if (!in_multiline_comment)
        {
            cleaned_line[j++] = line[i++];
        }
        else
        {
            i++; // Skip character in multi-line comment
        }
    }

    cleaned_line[j] = '\0';
    return cleaned_line;
}

int validateCharLiteral(const char *char_literal, int line_number, Error *error)
{
    int len = strlen(char_literal);

    // Must start and end with single quotes
    if (len < 3 || char_literal[0] != '\'' || char_literal[len - 1] != '\'')
    {
        error->type = UNCLOSED_CHAR;
        error->line_number = line_number;
        strcpy(error->description, "Invalid character literal format");
        return 0; // Invalid - fixed this logic
    }

    // Extract content between quotes
    char content[100];
    strncpy(content, char_literal + 1, len - 2);
    content[len - 2] = '\0';

    int content_len = strlen(content);
    

    // Check if it's a valid character literal
    if (content_len == 1)
    {
        // Single character - always valid
        return 1;
    }
    else if (content_len == 2 && content[0] == '\\')
    {
        // Escape sequence - valid if second character is a valid escape character
        char escape_char = content[1];
        
        if (escape_char == 'n' || escape_char == 't' || escape_char == 'r' || escape_char == 'b' || escape_char == 'f' || escape_char == 'a' || escape_char == 'v' || escape_char == '\\' || escape_char == '\'' || escape_char == '\"' || escape_char == '0')
        {
            return 1; // Valid escape sequence
        }
        else
        {
            error->type = UNCLOSED_CHAR;
            error->line_number = line_number;
            strcpy(error->description, "Invalid character literal - invalid escape sequence");
            return 0;
        }
    }
    else
    {
        // More than 2 characters or invalid format
        error->type = UNCLOSED_CHAR;
        error->line_number = line_number;
        strcpy(error->description, "Invalid character literal - too many characters");
        return 0;
    }
}

Error checkLineForErrors(char *line, int line_number)
{
    Error error;
    error.type = NO_ERROR;
    error.line_number = line_number;
    strcpy(error.description, "No error");

    if (line == NULL)
        return error;

    // Remove comments from the line
    char *cleaned_line = removeComments(line);

    // Skip preprocessor directives
    char *trimmed = cleaned_line;
    while (isspace(*trimmed))
        trimmed++;
    if (*trimmed == '#')
        return error; // Skip preprocessor lines

    // If line is empty after removing comments, skip error checking
    if (strlen(trimmed) == 0)
        return error;

    int len = strlen(cleaned_line);
    int in_string = 0;
    int in_char = 0;
    int string_start = -1;
    int char_start = -1;
    int has_semicolon = 0;
    int line_brace_count = 0;
    int line_paren_count = 0;
    int line_bracket_count = 0;

    char char_literals[100][100]; // Store character literals found
    int char_literal_count = 0;
    int temp_in_string = 0;
    int temp_in_char = 0;
    int char_literal_start = -1;

    for (int i = 0; i < len; i++)
    {
        char ch = cleaned_line[i];

        // Handle escape sequences first
        if ((temp_in_string || temp_in_char) && ch == '\\' && i + 1 < len)
        {
            i++; // Skip the escaped character
            continue;
        }

        if (ch == '\"' && !temp_in_char)
        {
            temp_in_string = !temp_in_string;
        }
        else if (ch == '\'' && !temp_in_string)
        {
            if (!temp_in_char)
            {
                temp_in_char = 1;
                char_literal_start = i;
            }
            else
            {
                temp_in_char = 0;
                // Extract the character literal
                int literal_len = i - char_literal_start + 1;
                strncpy(char_literals[char_literal_count], &cleaned_line[char_literal_start], literal_len);
                char_literals[char_literal_count][literal_len] = '\0';

                // Validate the character literal
                if (!validateCharLiteral(char_literals[char_literal_count], line_number, &error))
                {
                    return error; // Return the error immediately
                }

                char_literal_count++;
                char_literal_start = -1;
            }
        }
    }

    // Reset for main scanning loop
    in_string = 0;
    in_char = 0;

    for (int i = 0; i < len; i++)
    {
        char ch = cleaned_line[i];

        // Handle escape sequences first
        if ((in_string || in_char) && ch == '\\' && i + 1 < len)
        {
            i++; // Skip the escaped character
            continue;
        }

        // Handle string literals
        if (ch == '\"' && !in_char)
        {
            if (!in_string)
            {
                in_string = 1;
                string_start = i;
            }
            else
            {
                in_string = 0;
                string_start = -1;
            }
        }
        // Handle character literals
        else if (ch == '\'' && !in_string)
        {
            if (!in_char)
            {
                in_char = 1;
                char_start = i;
            }
            else
            {
                in_char = 0;
                char_start = -1;
            }
        }
        // Handle brackets, braces, and parentheses (only if not in string/char)
        else if (!in_string && !in_char)
        {
            switch (ch)
            {
            case '{':
                brace_count++;
                line_brace_count++;
                break;
            case '}':
                brace_count--;
                line_brace_count--;
                if (brace_count < 0)
                {
                    error.type = MISSING_CLOSING_BRACE;
                    error.line_number = line_number;
                    strcpy(error.description, "Extra closing brace '}' found");
                    return error;
                }
                break;
            case '(':
                paren_count++;
                line_paren_count++;
                break;
            case ')':
                paren_count--;
                line_paren_count--;
                if (paren_count < 0)
                {
                    error.type = MISSING_CLOSING_PAREN;
                    error.line_number = line_number;
                    strcpy(error.description, "Extra closing parenthesis ')' found");
                    return error;
                }
                break;
            case '[':
                bracket_count++;
                line_bracket_count++;
                break;
            case ']':
                bracket_count--;
                line_bracket_count--;
                if (bracket_count < 0)
                {
                    error.type = MISMATCHED_BRACKET;
                    error.line_number = line_number;
                    strcpy(error.description, "Extra closing bracket ']' found");
                    return error;
                }
                break;
            case ';':
                has_semicolon = 1;
                break;
            }
        }
    }

    // Check for unclosed string literal
    if (in_string)
    {
        error.type = UNCLOSED_STRING;
        error.line_number = line_number;
        strcpy(error.description, "Unclosed string literal");
        return error;
    }

    // Check for unclosed character literal
    if (in_char)
    {
        error.type = UNCLOSED_CHAR;
        error.line_number = line_number;
        strcpy(error.description, "Unclosed character literal");
        return error;
    }

    // Check for missing semicolon using new logic
    char final_trimmed[1000];
    strcpy(final_trimmed, cleaned_line);

    // Remove leading and trailing whitespace
    char *start = final_trimmed;
    while (isspace(*start))
        start++;

    char *end = start + strlen(start) - 1;
    while (end > start && isspace(*end))
        end--;
    *(end + 1) = '\0';

    // Check if line needs semicolon
    if (strlen(start) > 0 && start[0] != '#' && line_brace_count == 0 && !has_semicolon)
    {
        // Check if this is a function declaration or control statement
        if (!isStatementWithBrace(line))
        {
            // Additional check: make sure it's not just a closing brace or empty statement
            int has_content = 0;
            for (int i = 0; start[i] != '\0'; i++)
            {
                if (!isspace(start[i]) && start[i] != '{' && start[i] != '}')
                {
                    has_content = 1;
                    break;
                }
            }

            if (has_content)
            {
                error.type = MISSING_SEMICOLON;
                error.line_number = line_number;
                strcpy(error.description, "Missing semicolon ';' at end of statement");
                return error;
            }
        }
    }

    return error;
}