#include "tiny.h"

static Token current_token;
static Token prev_token;

static void advance() {
    prev_token = current_token;
    current_token = lexer_next_token();
}

static int match(TokenType type) {
    if (current_token.type == type) {
        advance();
        return 1;
    }
    return 0;
}

static void consume(TokenType type, const char *message) {
    if (current_token.type == type) {
        advance();
        return;
    }
    fprintf(stderr, "Error: %s (got '%s')\n", message, current_token.text);
    exit(1);
}

static ASTNode *make_node(NodeType type) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = type;
    return node;
}

static ASTNode *expression();

static ASTNode *primary() {
    if (match(TOKEN_INT)) {
        ASTNode *node = make_node(NODE_INT);
        node->data.value = atoi(prev_token.text);
        return node;
    }
    if (match(TOKEN_IDENT)) {
        ASTNode *node = make_node(NODE_IDENT);
        node->data.name = strdup(prev_token.text);
        return node;
    }
    if (match(TOKEN_LPAREN)) {
        ASTNode *node = expression();
        consume(TOKEN_RPAREN, "Expected ')' after expression.");
        return node;
    }
    fprintf(stderr, "Error: Expected expression, got '%s'\n", current_token.text);
    exit(1);
}

static ASTNode *term() {
    ASTNode *node = primary();
    while (match(TOKEN_STAR) || match(TOKEN_SLASH)) {
        char op = prev_token.text[0];
        ASTNode *right = primary();
        ASTNode *new_node = make_node(NODE_BINARY_OP);
        new_node->data.binary_op.op = op;
        new_node->data.binary_op.left = node;
        new_node->data.binary_op.right = right;
        node = new_node;
    }
    return node;
}

static ASTNode *expression() {
    ASTNode *node = term();
    while (match(TOKEN_PLUS) || match(TOKEN_MINUS)) {
        char op = prev_token.text[0];
        ASTNode *right = term();
        ASTNode *new_node = make_node(NODE_BINARY_OP);
        new_node->data.binary_op.op = op;
        new_node->data.binary_op.left = node;
        new_node->data.binary_op.right = right;
        node = new_node;
    }
    return node;
}

static ASTNode *statement() {
    if (match(TOKEN_VAR)) {
        consume(TOKEN_IDENT, "Expected identifier after 'var'.");
        char *name = strdup(prev_token.text);
        consume(TOKEN_EQUALS, "Expected '=' after identifier.");
        ASTNode *value = expression();
        consume(TOKEN_SEMICOLON, "Expected ';' after variable declaration.");
        ASTNode *node = make_node(NODE_VAR_DECL);
        node->data.var_decl.name = name;
        node->data.var_decl.value = value;
        return node;
    } else if (match(TOKEN_PRINT)) {
        ASTNode *expr = expression();
        consume(TOKEN_SEMICOLON, "Expected ';' after print statement.");
        ASTNode *node = make_node(NODE_PRINT_STMT);
        node->data.print_stmt.expr = expr;
        return node;
    }
    fprintf(stderr, "Error: Expected statement, got '%s'\n", current_token.text);
    exit(1);
}

ASTNode *parse_program() {
    advance(); // Initialize current_token
    
    ASTNode *root = make_node(NODE_PROGRAM);
    int capacity = 100;
    root->data.program.statements = malloc(sizeof(ASTNode*) * capacity);
    root->data.program.statement_count = 0;

    while (current_token.type != TOKEN_EOF) {
        if (root->data.program.statement_count >= capacity) {
            capacity *= 2;
            root->data.program.statements = realloc(root->data.program.statements, sizeof(ASTNode*) * capacity);
        }
        root->data.program.statements[root->data.program.statement_count++] = statement();
    }
    
    return root;
}
