#include <stdio.h>
#include "lexer.h"

static const char* getTokenTypeName(TokenType type) {
    switch (type) {
        case KEYWORD:
            return "KEYWORD";
        case OPERATOR:
            return "OPERATOR";
        case SPECIAL_CHARACTER:
            return "SPECIAL_CHARACTER";
        case CONSTANT:
            return "CONSTANT";
        case IDENTIFIER:
            return "IDENTIFIER";
        case PREPROCESSOR_DIRECTIVE:
            return "PREPROCESSOR_DIRECTIVE";
        default:
            return "UNKNOWN";
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "ERROR: Command must be of %s <source_file.c>\n", argv[0]);
        return 1;
    }

    initializeLexer(argv[1]);

    Token token;
    while ((token = getNextToken()).type != UNKNOWN) {
        printf("Token: %-20s Type: %s\n", token.lexeme, getTokenTypeName(token.type));
    }

    closeFile();
    return 0;
}
