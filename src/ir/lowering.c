#include <error.h>
#include <ir/lowering.h>

static IRValue lower_expression(ASTNode *node) {
    switch (node->kind) {
        case AST_NODE_INTEGER:
            return (IRValue){
                .type     = IR_TYPE_I32,
                .kind     = IR_VALUE_CONSTANT,
                .constant = (int32_t)node->integer.value,
            };
        default:
            fatalf("error: lower_expression(): invalid expression node");
    }
}
static void lower_statement(Arena *arena, ASTNode *node, IRBlock *block) {
    switch (node->kind) {
        case AST_NODE_RETURN: {
            IRInstruction *instruction = arena_alloc(arena, sizeof(IRInstruction));
            *instruction = (IRInstruction){
                .opcode         = IR_OPCODE_RETURN,
                .ret.expression = lower_expression(node->ret.expression),
            };

            ir_append(block, instruction);
            break;
        }
        default:
            fatalf("error: lower_statement(): invalid statement node");
    }
}

IRFunction *ir_lower(Arena *arena, ASTNode *node) {
    if (node->kind != AST_NODE_FUNCTION) fatalf("error: ir_lower(): expected function node");
    IRBlock *entry = arena_alloc(arena, sizeof(IRBlock));
    *entry = (IRBlock){
        .first = NULL,
        .last  = NULL,
    };

    IRFunction *function = arena_alloc(arena, sizeof(IRFunction));
    *function = (IRFunction){
        .name   = node->function.name.lexeme,
        .length = node->function.name.length,
        .type   = IR_TYPE_I32,
        .entry  = entry,
    };

    lower_statement(arena, node->function.body, entry);
    return function;
}