#ifndef TINY_H
#define TINY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- Lexer ---

typedef enum {
    TOKEN_VAR,
    TOKEN_PRINT,
    TOKEN_IDENT,
    TOKEN_INT,
    TOKEN_EQUALS,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_SEMICOLON,
    TOKEN_EOF,
    TOKEN_ERROR
} TokenType;

typedef struct {
    TokenType type;
    char *text;
    int length;
} Token;

void lexer_init(const char *source);
Token lexer_next_token();

// --- Parser ---

typedef enum {
    NODE_PROGRAM,
    NODE_VAR_DECL,
    NODE_PRINT_STMT,
    NODE_BINARY_OP,
    NODE_IDENT,
    NODE_INT
} NodeType;

typedef struct ASTNode {
    NodeType type;
    union {
        // For NODE_PROGRAM
        struct {
            struct ASTNode **statements;
            int statement_count;
        } program;
        // For NODE_VAR_DECL
        struct {
            char *name;
            struct ASTNode *value;
        } var_decl;
        // For NODE_PRINT_STMT
        struct {
            struct ASTNode *expr;
        } print_stmt;
        // For NODE_BINARY_OP
        struct {
            char op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binary_op;
        // For NODE_IDENT
        char *name;
        // For NODE_INT
        int value;
    } data;
} ASTNode;

ASTNode *parse_program();

// --- Code Generator ---

void generate_code(ASTNode *root);

#endif
