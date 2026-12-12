#include <assert.h>
#include <arena.h>
#include <error.h>
#include <frontend/symbol.h>
#include <ir/lowering.h>

typedef struct Binding Binding;

typedef struct {
    Arena   *arena;
    IRBlock *block;
    size_t   next;
} IRBuilder;

struct Binding {
    Symbol  *symbol;
    IRValue  address;
    Binding *next;
};

typedef struct {
    Arena   *arena;
    Binding *head;
} BindingTable;

typedef struct {
    IRBuilder    builder;
    BindingTable bindings;
} Lowering;

static IRValue lower_integer_expression(Node *node, Lowering *lowering);
static IRValue lower_binary_expression(Node *node, Lowering *lowering);
static IRValue lower_expression(Node *node, Lowering *lowering);
static void lower_variable_declaration(Node *node, Lowering *lowering);
static void lower_block_statement(Node *node, Lowering *lowering);
static void lower_return_statement(Node *node, Lowering *lowering);
static void lower_expression_statement(Node *node, Lowering *lowering);
static void lower_statement(Node *node, Lowering *lowering);

/**************************************************
 * Helpers
 **************************************************/

static Binding *binding_table_get(BindingTable *table, Symbol *symbol) {
    assert(table);
    assert(symbol);
    for (Binding *binding = table->head; binding; binding = binding->next) if (binding->symbol == symbol) return binding;
    return NULL;
}

static Binding *binding_table_put(BindingTable *table, Symbol *symbol, IRValue address) {
    assert(table);
    assert(symbol);
    if (binding_table_get(table, symbol)) return NULL;
    Binding *binding = arena_alloc(table->arena, sizeof(Binding));
    *binding = (Binding){.symbol = symbol, .address = address, .next = table->head};
    table->head = binding;
    return binding;
}

static void binding_table_init(BindingTable *table, Arena *arena) {
    assert(table);
    assert(arena);
    *table = (BindingTable){.arena = arena};
}

static IRValue temporary(IRTypeKind type, IRBuilder *builder) {
    return (IRValue){.kind = IR_TMP, .type = type, .temporary = builder->next++};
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
 * Declarations
 **************************************************/

static void lower_variable_declaration(Node *node, Lowering *lowering) {
    IRBuilder *builder = &lowering->builder;
    IRValue address = temporary(IR_PTR, builder);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode             = IR_ALLOCA,
        .alloca.type        = IR_I32,
        .alloca.destination = address,
    };

    ir_append(builder->block, instruction);
    if (!binding_table_put(&lowering->bindings, node->variable.symbol, address))
        fatalf("error: lower_variable_declaration(): symbol is already bound");
    if (node->variable.initializer) {
        IRValue value = lower_expression(node->variable.initializer, lowering);
        IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
        *instruction               = (IRInstruction){
            .opcode        = IR_STORE,
            .store.value   = value,
            .store.address = address,
        };

        ir_append(builder->block, instruction);
    }
}

/**************************************************
 * Expressions
 **************************************************/

static IRValue lower_integer_expression(Node *node, Lowering *lowering) {
    (void)lowering;
    return (IRValue){
        .kind     = IR_CONST,
        .type     = IR_I32,
        .constant = (int32_t)node->integer.value,
    };
}

static IRValue lower_binary_expression(Node *node, Lowering *lowering) {
    IRBuilder *builder = &lowering->builder;
    IRValue left = lower_expression(node->binary.left, lowering);
    IRValue right = lower_expression(node->binary.right, lowering);
    IRValue destination = temporary(IR_I32, builder);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode             = opcode(node->binary.operator),
        .binary.destination = destination,
        .binary.left        = left,
        .binary.right       = right,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static IRValue lower_id_expression(Node *node, Lowering *lowering) {
    IRBuilder *builder = &lowering->builder;
    Binding *binding = binding_table_get(&lowering->bindings, node->id.symbol);
    if (!binding) fatalf("error: lower_id_expression(): %.*s is not bound", (int)node->id.symbol->name.length, node->id.symbol->name.lexeme);
    IRValue address = binding->address;
    IRValue destination = temporary(IR_I32, builder);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode           = IR_LOAD,
        .load.destination = destination,
        .load.address     = address,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static IRValue lower_expression(Node *node, Lowering *lowering) {
    switch (node->kind) {
        case ND_INTEGER: return lower_integer_expression(node, lowering);
        case ND_BINARY:  return lower_binary_expression(node, lowering);
        case ND_ID:      return lower_id_expression(node, lowering);
        default:         fatalf("error: lower_expression(): invalid expression node");
    }
}

/**************************************************
 * Statements
 **************************************************/

static void lower_block_statement(Node *node, Lowering *lowering) {
    for (Node *statement = node->block.first; statement; statement = statement->next) {
        if (lowering->builder.block->last && lowering->builder.block->last->opcode == IR_RETURN) break;
        switch (statement->kind) {
            case ND_VARIABLE: lower_variable_declaration(statement, lowering); break;
            default:          lower_statement(statement, lowering);            break;
        }
    }
}

static void lower_return_statement(Node *node, Lowering *lowering) {
    IRBuilder *builder = &lowering->builder;
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode    = IR_RETURN,
        .ret.value = lower_expression(node->ret.value, lowering),
    };

    ir_append(builder->block, instruction);
}

static void lower_expression_statement(Node *node, Lowering *lowering) {
    lower_expression(node, lowering);
}

static void lower_statement(Node *node, Lowering *lowering) {
    switch (node->kind) {
        case ND_BLOCK:  lower_block_statement(node, lowering);      break;
        case ND_INTEGER:
        case ND_BINARY:
        case ND_ID:     lower_expression_statement(node, lowering); break;
        case ND_RETURN: lower_return_statement(node, lowering);     break;
        default:        fatalf("error: lower_statement(): invalid statement node");
    }
}

/**************************************************
 * Public
 **************************************************/

IRFunction *ir_lower(Arena *arena, Node *node) {
    assert(arena);
    assert(node);
    if (node->kind != ND_FUNCTION) fatalf("error: ir_lower(): expected function node");
    IRFunction *function = arena_alloc(arena, sizeof(IRFunction));
    *function            = (IRFunction){
        .name   = node->function.name.lexeme,
        .length = node->function.name.length,
        .type   = IR_I32,
        .entry  = arena_alloc(arena, sizeof(IRBlock)),
    };

    *function->entry = (IRBlock){0};
    Lowering lowering = {
        .builder = {
            .arena = arena,
            .block = function->entry,
        },
    };

    binding_table_init(&lowering.bindings, arena);
    lower_statement(node->function.body, &lowering);
    return function;
}