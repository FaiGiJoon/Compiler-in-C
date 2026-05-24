#include "tiny.h"

static char **variables = NULL;
static int var_count = 0;
static int var_capacity = 0;

static int get_var_offset(char *name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(variables[i], name) == 0) {
            return (i + 1) * 8;
        }
    }
    if (var_count >= var_capacity) {
        var_capacity = (var_capacity == 0) ? 100 : var_capacity * 2;
        variables = realloc(variables, sizeof(char *) * var_capacity);
    }
    variables[var_count++] = name;
    return var_count * 8;
}

static void generate_expr(ASTNode *node) {
    if (node->type == NODE_INT) {
        printf("    pushq $%d\n", node->data.value);
    } else if (node->type == NODE_IDENT) {
        int offset = get_var_offset(node->data.name);
        printf("    pushq -%d(%%rbp)\n", offset);
    } else if (node->type == NODE_BINARY_OP) {
        generate_expr(node->data.binary_op.left);
        generate_expr(node->data.binary_op.right);
        printf("    popq %%rdi\n");
        printf("    popq %%rax\n");
        switch (node->data.binary_op.op) {
            case '+': printf("    addq %%rdi, %%rax\n"); break;
            case '-': printf("    subq %%rdi, %%rax\n"); break;
            case '*': printf("    imulq %%rdi, %%rax\n"); break;
            case '/':
                printf("    cqto\n");
                printf("    idivq %%rdi\n");
                break;
        }
        printf("    pushq %%rax\n");
    }
}

static void generate_stmt(ASTNode *node) {
    if (node->type == NODE_VAR_DECL) {
        generate_expr(node->data.var_decl.value);
        int offset = get_var_offset(node->data.var_decl.name);
        printf("    popq %%rax\n");
        printf("    movq %%rax, -%d(%%rbp)\n", offset);
    } else if (node->type == NODE_PRINT_STMT) {
        generate_expr(node->data.print_stmt.expr);
        printf("    popq %%rdi\n");
        printf("    call print_int\n");
    }
}

void generate_code(ASTNode *root) {
    printf(".data\n");
    printf("fmt: .string \"%%ld\\n\"\n");
    printf(".text\n");
    printf(".globl main\n");
    printf("print_int:\n");
    printf("    pushq %%rbp\n");
    printf("    movq %%rsp, %%rbp\n");
    printf("    movq %%rdi, %%rsi\n");
    printf("    leaq fmt(%%rip), %%rdi\n");
    printf("    movq $0, %%rax\n");
    printf("    call printf@PLT\n");
    printf("    popq %%rbp\n");
    printf("    ret\n");
    printf("main:\n");
    printf("    pushq %%rbp\n");
    printf("    movq %%rsp, %%rbp\n");
    printf("    subq $8000, %%rsp\n"); // Reserve space for 1000 variables for now

    for (int i = 0; i < root->data.program.statement_count; i++) {
        generate_stmt(root->data.program.statements[i]);
    }

    printf("    movq $0, %%rax\n");
    printf("    leave\n");
    printf("    ret\n");
}
