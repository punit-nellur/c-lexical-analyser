#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "lexer.h"

static const char* keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
};

static const char* operators = "+-*/%=!<>|&";
static const char* specialCharacters = ",;{}()[]";

static FILE *f;

void initializeLexer(const char* filename)                      //opening file if the file is valid
{
    char *ptr = strrchr(filename, '.');  
    if(ptr == NULL || strcmp(ptr, ".c") != 0)
    {
        fprintf(stderr, "Invalid file name\n");
        return;
    }
    f = fopen(filename, "r");
    if(f == NULL)
    {
        perror("Error ");
        return;
    }
}

Token getNextToken()                    //to get token and categorizing type
{
    Token temp = {0};
    int i = 0;
    int ch;

    if(f == NULL)
    {
        temp.type = UNKNOWN;
        return temp;
    } 
    
    while(1)
    {
        while((ch = getc(f)) != EOF && isspace(ch))              //skipping space for every call
        {
        }

        if(ch == '/')                       //for skipping the comment lines by lookahead method
        {
            int next = fgetc(f);
            if(next == '/')
            {
                while((ch = fgetc(f)) != EOF && ch != '\n')
                {
                }
                continue;
            }
            else if(next == '*')
            {
                int prev = 0;
                while((ch = fgetc(f)) != EOF)
                {
                    if(prev == '*' && ch == '/')                    //lookback for checking multi line comment
                        break;
                    prev = ch;
                }
                continue;
            }
            else
            {
                if(next != EOF)
                    ungetc(next, f);
            }
        }
        break;
    }

    if(ch == EOF)
    {
        temp.type = UNKNOWN;
        return temp;
    }

    if(ch == '#')                       //preprocessor directives
    {
        temp.lexeme[i++] = ch;
        while(1)
        {
            ch = fgetc(f);
            if(ch == '\n' || ch == EOF)
            {
                if(ch != EOF)
                    ungetc(ch, f);
                temp.lexeme[i] = '\0';
                break;
            }
            if(i < MAX_TOKEN_SIZE - 1)
                temp.lexeme[i++] = ch;
        }
        temp.type = PREPROCESSOR_DIRECTIVE;
        return temp;
    }

    if(ch == '"')                       //for strings
    {
        temp.lexeme[i++] = ch;
        while(1)
        {
            ch = fgetc(f);
            if(ch == EOF || ch == '\n')
            {
                if(ch != EOF)
                    ungetc(ch, f);
                temp.lexeme[i] = '\0';
                temp.type = UNKNOWN;
                return temp;
            }
            if(i < MAX_TOKEN_SIZE - 1)
                temp.lexeme[i++] = ch;
            if(ch == '\\')                  //if escape character found
            {
                int esc = fgetc(f);
                if(esc != EOF)
                {
                    if(i < MAX_TOKEN_SIZE - 1)
                        temp.lexeme[i++] = esc;
                }
                continue;
            }
            if(ch == '"')
            {
                temp.lexeme[i] = '\0';
                temp.type = CONSTANT;
                return temp;
            }
        }
    }

    if(ch == '\'')              //for reading character const
    {
        temp.lexeme[i++] = ch;
        ch = fgetc(f);
        if(ch == EOF || ch == '\n' || ch == '\'')
        {
            if(ch != EOF && ch != '\'')
                ungetc(ch, f);
            else if(ch == '\'' && i < MAX_TOKEN_SIZE - 1)
                temp.lexeme[i++] = ch;
            temp.lexeme[i] = '\0';
            temp.type = UNKNOWN;
            return temp;
        }
        if(i < MAX_TOKEN_SIZE - 1)
            temp.lexeme[i++] = ch;
        if(ch == '\\')
        {
            int esc = fgetc(f);
            if(esc != EOF && esc != '\n')
            {
                if(i < MAX_TOKEN_SIZE - 1)
                    temp.lexeme[i++] = esc;
            }
        }
        ch = fgetc(f);
        if(ch == '\'')
        {
            if(i < MAX_TOKEN_SIZE - 1)
                temp.lexeme[i++] = ch;
            temp.lexeme[i] = '\0';
            temp.type = CONSTANT;
        }
        else
        {
            if(ch != EOF)
                ungetc(ch, f);
            temp.lexeme[i] = '\0';
            temp.type = UNKNOWN;
        }
        return temp;
    }

    if(isalpha(ch) || ch == '_')        //for char starting with underscore or alphabates
    {
        temp.lexeme[i++] = ch;
        while(1)
        {
            ch = fgetc(f);
            if(isalnum(ch) || ch == '_')
            {
                if(i < MAX_TOKEN_SIZE - 1)
                    temp.lexeme[i++] = ch;
            }
            else
            {
                if(ch != EOF)
                    ungetc(ch, f);
                temp.lexeme[i] = '\0';
                break;
            }
        }
        categorizeToken(&temp);                 //categorizing the token
        return temp;
    }
    temp.lexeme[i++] = ch;
    temp.lexeme[i] = '\0';
    if(isOperator(temp.lexeme))                 //if it is operator
    {
        int next = fgetc(f);
        if(next != EOF)
        {
            temp.lexeme[i++] = next;
            temp.lexeme[i] = '\0';
            if(isOperator(temp.lexeme))             //checking for componund operator
            {

            }
            else
            {
                ungetc(next, f);
                temp.lexeme[--i] = '\0';
            }
        }
        temp.type = OPERATOR;
    }
    else if(isSpecialCharacter(ch))     //if special character
    {
        temp.type = SPECIAL_CHARACTER;
    }
    else if(isdigit(ch))                            //if digits
    {
        int dec = 0;
        int fractdigit = 0;

        while (1)
        {
            ch = fgetc(f);

            if (isdigit(ch))
            {
                if (dec)
                    fractdigit = 1;

                if (i < MAX_TOKEN_SIZE - 1)
                    temp.lexeme[i++] = ch;
            }
            else if (ch == '.' && !dec)
            {
                dec = 1;
                if (i < MAX_TOKEN_SIZE - 1)
                    temp.lexeme[i++] = ch;
            }
            else
            {
                if (ch != EOF)
                    ungetc(ch, f);

                temp.lexeme[i] = '\0';
                break;
            }
        }

        if (dec && !fractdigit)
            temp.type = UNKNOWN;
        else
            temp.type = CONSTANT;
    }
    else                    //if nothing evaluated then type assigned to unknown
    {
        temp.type = UNKNOWN;
    }
    return temp;
}

void categorizeToken(Token* token)
{
    if(isKeyword(token->lexeme))
    {
        token->type = KEYWORD;
    }
    else if(isIdentifier(token->lexeme))
    {
        token->type = IDENTIFIER;
    }
    else
    {
        token->type = UNKNOWN;
    }
}

int isOperator(const char* str)
{
    static const char* twoOperators[] = {"==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=", "*=", "/=", "%="};
    size_t len = strlen(str);

    if(len == 1)
    {
        return strchr(operators, str[0]) != NULL;
    }
    if(len == 2)
    {
        int numTwoChar = sizeof(twoOperators) / sizeof(twoOperators[0]);
        for(int i = 0; i < numTwoChar; i++)
        {
            if(strcmp(twoOperators[i], str) == 0)
                return 1;
        }
    }
    return 0;
}

int isKeyword(const char* str)
{
    int i = 0;

    for(i = 0; i < MAX_KEYWORDS; i++)
    {
        if(strcmp(keywords[i], str) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int isSpecialCharacter(char ch)
{
    return ch != '\0' && strchr(specialCharacters, ch) != NULL;
}

int isIdentifier(const char* str)
{
    if(str == NULL || str[0] == '\0')
        return 0;

    if(!isalpha((unsigned char)str[0]) && str[0] != '_')
        return 0;

    for(int i = 1; str[i] != '\0'; i++)
    {
        if(!isalnum((unsigned char)str[i]) && str[i] != '_')
            return 0;
    }

    if(isKeyword(str))
        return 0;

    return 1;
}

void closeFile()
{
    if(f != NULL)
    {
        fclose(f);
        f = NULL;
    }
}


