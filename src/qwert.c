#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum { 
    TOKEN_EOL, 
    TOKEN_NUM, 
    TOKEN_PRINT, 
    TOKEN_EOF 
} TokType;

typedef struct {
    TokType type;
    char text[64];
    long num;
} Token;

void code_to_token(char** code, Token* token) {
    long cursor = -1;

    while (1) {
        while (**code == ' ' || **code == '\n' || **code == '\r') (*code)++;

        if (**code == '\0') {
            cursor++;
            token[cursor].type = TOKEN_EOF;
            strcpy(token[cursor].text, "EOF");
            break; 
        }

        cursor++;

        if (**code == ';') {
            (*code)++;
            token[cursor].type = TOKEN_EOL;
            strcpy(token[cursor].text, "EOL");
            continue; 
        }

        if (strncmp(*code, "print", 5) == 0) {
            *code += 5;
            token[cursor].type = TOKEN_PRINT;
            strcpy(token[cursor].text, "print");
            continue;
        }

        if (isdigit(**code)) {
            token[cursor].num = 0;
            while (isdigit(**code)) {
                token[cursor].num = token[cursor].num*10+**code-'0';
                (*code)++;
            }
            token[cursor].type = TOKEN_NUM;
            continue;
        }

        
        printf("\nqwert: Unknown token\n\n");
        exit(2);
    }
}

Token get_token(Token* token, long index) { return token[index]; }

int main() {
    char* my_code = "print 1;\nprint 99999;";
    Token tokens[256];
    
    code_to_token(&my_code, tokens);
    
    for (short i = 0; tokens[i].type != TOKEN_EOF; i++) {
        switch (tokens[i].type) {
            case TOKEN_PRINT:
                if (tokens[i + 1].type == TOKEN_NUM) {
                    printf("%d\n", tokens[++i].num);
                }
                if (tokens[++i].type == TOKEN_EOL) {
                    break;
                } else {
                    printf("\nqwert: Syntax Error\n\n");
                    exit(1);
                }
        }
    }

    for (short i = 0; tokens[i].type != TOKEN_EOF; i++) printf("token %d - %d\n", i, tokens[i].type);
    
    return 0;
}