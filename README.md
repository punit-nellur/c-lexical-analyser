Lexical Analyzer in C
=====================

Overview
--------
A lexical analyzer (lexer or scanner) is the first phase of a compiler. It reads
raw C source code character by character, ignores whitespace and comments, and
groups characters into meaningful units called tokens along with their token
types.

Project Files
-------------
- main.c   : Entry point that validates CLI arguments, runs the token loop,
             and prints aligned token names and types.
- lexer.h  : Defines TokenType, Token, buffer limits, and lexer function
             declarations.
- lexer.c  : Implements file handling, comment/whitespace skipping, token
             scanning, and classification helpers.
- test.c   : Sample C file covering directives, comments, keywords,
             identifiers, operators, special characters, numbers, strings,
             and character constants.
- sum.c    : Sample C test file without comments.

Supported Token Types
---------------------
- KEYWORD                : Reserved C words (e.g., int, float, if, return)
- IDENTIFIER             : Variable and function names
- OPERATOR               : Single and compound operators (+, =, ++, +=, >=, &&)
- SPECIAL_CHARACTER      : Punctuation and delimiters (, ; { } ( ) [ ])
- CONSTANT               : Integer/float numbers, character constants, strings
- PREPROCESSOR_DIRECTIVE : Lines starting with # (e.g., #include, #define)
- UNKNOWN                : Unrecognized tokens or end-of-file marker

Workflow
--------
1. Startup & File Validation:
   The program takes a .c source file path from the command line. main()
   verifies the argument count and calls initializeLexer() to check the .c
   extension and open the file.

2. Skipping Whitespace & Comments:
   Each call to getNextToken() skips leading whitespace, single-line comments
   (// ...), and multi-line block comments (/* ... */).

3. Scanning & Categorization:
   Depending on the next character, getNextToken() extracts the lexeme and
   assigns its TokenType:
   - '#'                  -> Reads the directive line as PREPROCESSOR_DIRECTIVE.
   - '"' or '\''          -> Reads string literals or character constants
                             (supporting '\' escape sequences) as CONSTANT.
   - Letter or '_'        -> Reads the word and calls categorizeToken(),
                             checking isKeyword() and isIdentifier() to mark
                             it as KEYWORD or IDENTIFIER.
   - Operator symbol      -> Uses isOperator() with one-character lookahead
                             to identify single or two-character OPERATORs.
   - Special character    -> Checked via isSpecialCharacter() for delimiters.
   - Digit                -> Reads integer or decimal numbers as CONSTANT.
   - EOF / invalid input  -> Returns UNKNOWN.

4. Output & Cleanup:
   main() loops until UNKNOWN is returned, printing each token lexeme and its
   type name via getTokenTypeName() in aligned columns, and then calls
   closeFile() before exiting.

How to Compile and Run
----------------------
  gcc main.c lexer.c
  ./a.out test.c        
  a.exe test.c          
