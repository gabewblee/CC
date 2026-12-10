#include <arena.h>
#include <error.h>
#include <ir/lowering.h>

typedef struct {
    Arena *arena;
    size_t next;
} Lowering;

static IRValue lower_integer_expression(Node *node, IRBlock *block, Lowering *lowering);
static IRValue lower_binary_expression(Node *node, IRBlock *block, Lowering *lowering);
static IRValue lower_expression(Node *node, IRBlock *block, Lowering *lowering);
static void lower_block_statement(Node *node, IRBlock *block, Lowering *lowering);
static void lower_return_statement(Node *node, IRBlock *block, Lowering *lowering);
static void lower_expression_statement(Node *node, IRBlock *block, Lowering *lowering);
static void lower_statement(Node *node, IRBlock *block, Lowering *lowering);

/**************************************************
 * Helpers
 **************************************************/

static IRValue temporary(IRTypeKind type, Lowering *lowering) {
    return (IRValue){.kind = IR_TMP, .type = type, .temporary = lowering->next++};
}

static IROpcodeKind opcode(TokenKind kind) {
    switch (kind) {
        case TK_PLUS:    return IR_ADD;
        case TK_MINUS:   return IR_SUB;
        case TK_STAR:    return IR_MUL;
        case TK_SLASH:   return IR_DIV;
        case TK_PERCENT: return IR_MOD;
        default:         fatalf("error: opcode(): invalid operator token kind");
    }
}

/**************************************************
 * Expressions
 **************************************************/

static IRValue lower_integer_expression(Node *node, IRBlock *block, Lowering *lowering) {
    (void)block;
    (void)lowering;
    return (IRValue){
        .kind     = IR_CONST,
        .type     = IR_I32,
        .constant = (int32_t)node->integer.value,
    };
}

static IRValue lower_binary_expression(Node *node, IRBlock *block, Lowering *lowering) {
    IRValue left = lower_expression(node->binary.left, block, lowering);
    IRValue right = lower_expression(node->binary.right, block, lowering);
    IRValue destination = temporary(IR_I32, lowering);
    IRInstruction *instruction = arena_alloc(lowering->arena, sizeof(IRInstruction));
    *instruction = (IRInstruction){
        .opcode             = opcode(node->binary.operator),
        .binary.destination = destination,
        .binary.left        = left,
        .binary.right       = right,
    };

    ir_append(block, instruction);
    return destination;
}

static IRValue lower_expression(Node *node, IRBlock *block, Lowering *lowering) {
    switch (node->kind) {
        case ND_INTEGER: return lower_integer_expression(node, block, lowering);
        case ND_BINARY:  return lower_binary_expression(node, block, lowering);
        default:         fatalf("error: lower_expression(): invalid expression node");
    }
}

/**************************************************
 * Statements
 **************************************************/

static void lower_block_statement(Node *node, IRBlock *block, Lowering *lowering) {
    for (Node *statement = node->block.first; statement; statement = statement->next) {
        if (block->last && block->last->opcode == IR_RETURN) break;
        lower_statement(statement, block, lowering);
    }
}

static void lower_return_statement(Node *node, IRBlock *block, Lowering *lowering) {
    IRInstruction *instruction = arena_alloc(lowering->arena, sizeof(IRInstruction));
    *instruction = (IRInstruction){
        .opcode    = IR_RETURN,
        .ret.value = lower_expression(node->ret.value, block, lowering),
    };

    ir_append(block, instruction);
}

static void lower_expression_statement(Node *node, IRBlock *block, Lowering *lowering) {
    lower_expression(node, block, lowering);
}

static void lower_statement(Node *node, IRBlock *block, Lowering *lowering) {
    switch (node->kind) {
        case ND_BLOCK:  lower_block_statement(node, block, lowering);      break;
        case ND_INTEGER:
        case ND_BINARY: lower_expression_statement(node, block, lowering); break;
        case ND_RETURN: lower_return_statement(node, block, lowering);     break;
        default:        fatalf("error: lower_statement(): invalid statement node");
    }
}

/**************************************************
 * Public
 **************************************************/

IRFunction *ir_lower(Arena *arena, Node *node) {
    if (node->kind != ND_FUNCTION) fatalf("error: ir_lower(): expected function node");
    IRFunction *function = arena_alloc(arena, sizeof(IRFunction));
    *function = (IRFunction){
        .name   = node->function.name.lexeme,
        .length = node->function.name.length,
        .type   = IR_I32,
        .entry  = arena_alloc(arena, sizeof(IRBlock)),
    };

    *function->entry = (IRBlock){0};
    Lowering lowering = {
        .arena = arena,
        .next  = 0,
    };

    lower_statement(node->function.body, function->entry, &lowering);
    return function;
}