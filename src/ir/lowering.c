#include <assert.h>
#include <arena.h>
#include <error.h>
#include <frontend/symbol.h>
#include <ir/lowering.h>
#include <stdbool.h>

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

static Binding *binding_table_get(BindingTable *table, Symbol *symbol);
static Binding *binding_table_put(BindingTable *table, Symbol *symbol, IRValue address);
static void binding_table_init(BindingTable *table, Arena *arena);
static IRValue ir_build_alloca(IRBuilder *builder, IRTypeKind type);
static IRValue ir_build_load(IRBuilder *builder, IRTypeKind type, IRValue address);
static void ir_build_store(IRBuilder *builder, IRValue address, IRValue value);
static IRValue ir_build_binary(IRBuilder *builder, IROpcodeKind kind, IRValue left, IRValue right);
static IRValue ir_build_comparison(IRBuilder *builder, IROpcodeKind kind, IRValue left, IRValue right);
static IRValue ir_build_zext(IRBuilder *builder, IRTypeKind type, IRValue value);
static void ir_build_return(IRBuilder *builder, IRValue value);
static IRValue ir_build_temporary(IRBuilder *builder, IRTypeKind type);
static IRValue ir_build_constant(int32_t constant);
static IROpcodeKind ir_opcode(TokenKind kind);
static bool is_comparison(IROpcodeKind kind);
static IRValue lower_integer_expression(Node *node, Lowering *lowering);
static IRValue lower_unary_expression(Node *node, Lowering *lowering);
static IRValue lower_binary_expression(Node *node, Lowering *lowering);
static IRValue lower_id_expression(Node *node, Lowering *lowering);
static IRValue lower_assignment_expression(Node *node, Lowering *lowering);
static IRValue lower_address(Node *node, Lowering *lowering);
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
    *binding         = (Binding){.symbol = symbol, .address = address, .next = table->head};
    table->head = binding;
    return binding;
}

static void binding_table_init(BindingTable *table, Arena *arena) {
    assert(table);
    assert(arena);
    *table = (BindingTable){.arena = arena};
}

static IRValue ir_build_alloca(IRBuilder *builder, IRTypeKind type) {
    /*
     * %x = alloca i32
     *
     * type: i32
     * destination: %x
     */
    IRValue destination = ir_build_temporary(builder, IR_PTR);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode             = IR_ALLOCA,
        .alloca.type        = type,
        .alloca.destination = destination,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static IRValue ir_build_load(IRBuilder *builder, IRTypeKind type, IRValue address) {
    /*
     * %a = load i32, ptr %x
     *
     * type: i32
     * destination: %a
     * address: %x
     */
    assert(address.type == IR_PTR);
    IRValue destination = ir_build_temporary(builder, type);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode           = IR_LOAD,
        .load.destination = destination,
        .load.address     = address,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static void ir_build_store(IRBuilder *builder, IRValue address, IRValue value) {
    /*
     * store i32 10, ptr %x
     *
     * type: i32
     * value: 10
     * address: %x
     */
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode        = IR_STORE,
        .store.address = address,
        .store.value   = value,
    };

    ir_append(builder->block, instruction);
}

static IRValue ir_build_binary(IRBuilder *builder, IROpcodeKind kind, IRValue left, IRValue right) {
    /*
     * %a = add i32 10, 20
     *
     * opcode: add
     * destination: %a
     * left: 10
     * right: 20
     */
    IRValue destination = ir_build_temporary(builder, IR_I32);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode             = kind,
        .binary.destination = destination,
        .binary.left        = left,
        .binary.right       = right,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static IRValue ir_build_comparison(IRBuilder *builder, IROpcodeKind kind, IRValue left, IRValue right) {
    /*
     * %c = icmp eq i32 10, 20
     *
     * opcode: icmp
     * destination: %c
     * left: 10
     * right: 20
     */
    IRValue destination = ir_build_temporary(builder, IR_I1);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode             = kind,
        .binary.destination = destination,
        .binary.left        = left,
        .binary.right       = right,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static IRValue ir_build_zext(IRBuilder *builder, IRTypeKind type, IRValue value) {
    /*
     * %z = zext i1 %c to i32
     *
     * opcode: zext
     * destination: %z
     * value: %c
     */
    assert(value.type < type);
    IRValue destination = ir_build_temporary(builder, type);
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode           = IR_ZEXT,
        .cast.destination = destination,
        .cast.value       = value,
    };

    ir_append(builder->block, instruction);
    return destination;
}

static void ir_build_return(IRBuilder *builder, IRValue value) {
    /*
     * ret i32 10
     *
     * opcode: ret
     * value: 10
     */
    IRInstruction *instruction = arena_alloc(builder->arena, sizeof(IRInstruction));
    *instruction               = (IRInstruction){
        .opcode    = IR_RETURN,
        .ret.value = value,
    };

    ir_append(builder->block, instruction);
}

static IRValue ir_build_temporary(IRBuilder *builder, IRTypeKind type) {
    return (IRValue){.kind = IR_TMP, .type = type, .temporary = builder->next++};
}

static IRValue ir_build_constant(int32_t constant) {
    return (IRValue){.kind = IR_CONST, .type = IR_I32, .constant = constant};
}

static IROpcodeKind ir_opcode(TokenKind kind) {
    switch (kind) {
        case TK_PLUS:         return IR_ADD;
        case TK_MINUS:        return IR_SUB;
        case TK_STAR:         return IR_MUL;
        case TK_SLASH:        return IR_DIV;
        case TK_PERCENT:      return IR_MOD;
        case TK_EQUAL:        return IR_EQ;
        case TK_NOTEQUAL:     return IR_NE;
        case TK_LESS:         return IR_LT;
        case TK_LESSEQUAL:    return IR_LE;
        case TK_GREATER:      return IR_GT;
        case TK_GREATEREQUAL: return IR_GE;
        default:              fatalf("error: ir_opcode(): invalid operator token kind");
    }
}

static bool is_comparison(IROpcodeKind kind) {
    return kind >= IR_EQ && kind <= IR_GE;
}

/**************************************************
 * Declarations
 **************************************************/

static void lower_variable_declaration(Node *node, Lowering *lowering) {
    IRValue address = ir_build_alloca(&lowering->builder, IR_I32);
    if (!binding_table_put(&lowering->bindings, node->variable.symbol, address)) fatalf("error: lower_variable_declaration(): symbol is already bound");
    if (node->variable.initializer) ir_build_store(&lowering->builder, address, lower_expression(node->variable.initializer, lowering));
}

/**************************************************
 * Expressions
 **************************************************/

static IRValue lower_integer_expression(Node *node, Lowering *lowering) {
    (void)lowering;
    return ir_build_constant((int32_t)node->integer.value);
}

static IRValue lower_unary_expression(Node *node, Lowering *lowering) {
    IRValue operand = lower_expression(node->unary.operand, lowering);
    switch (node->unary.operator) {
        case TK_PLUS:  return operand;
        case TK_MINUS: return ir_build_binary(&lowering->builder, IR_SUB, ir_build_constant(0), operand); /* sub i32, 0, x */
        case TK_TILDE: return ir_build_binary(&lowering->builder, IR_XOR, operand, ir_build_constant(-1)); /* xor i32, x, -1*/
        case TK_BANG:  return ir_build_zext(&lowering->builder, IR_I32, ir_build_comparison(&lowering->builder, IR_EQ, operand, ir_build_constant(0)));
        default:       fatalf("error: lower_unary_expression(): invalid operator token kind");
    }
}

static IRValue lower_binary_expression(Node *node, Lowering *lowering) {
    IRValue left = lower_expression(node->binary.left, lowering), right = lower_expression(node->binary.right, lowering);
    IROpcodeKind kind = ir_opcode(node->binary.operator);
    if (is_comparison(kind)) return ir_build_zext(&lowering->builder, IR_I32, ir_build_comparison(&lowering->builder, kind, left, right));
    return ir_build_binary(&lowering->builder, kind, left, right);
}

static IRValue lower_id_expression(Node *node, Lowering *lowering) {
    IRValue address = lower_address(node, lowering);
    return ir_build_load(&lowering->builder, IR_I32, address);
}

static IRValue lower_assignment_expression(Node *node, Lowering *lowering) {
    IRValue address = lower_address(node->assign.left, lowering), value = lower_expression(node->assign.right, lowering);
    ir_build_store(&lowering->builder, address, value);
    return value;
}

static IRValue lower_address(Node *node, Lowering *lowering) {
    switch (node->kind) {
        case ND_ID: {
            Binding *binding = binding_table_get(&lowering->bindings, node->id.symbol);
            if (!binding) fatalf("error: lower_address(): %.*s is not bound", (int)node->id.symbol->name.length, node->id.symbol->name.lexeme);
            return binding->address;
        }
        default: fatalf("error: lower_address(): invalid address node");
    }
}

static IRValue lower_expression(Node *node, Lowering *lowering) {
    switch (node->kind) {
        case ND_INTEGER: return lower_integer_expression(node, lowering);
        case ND_UNARY:   return lower_unary_expression(node, lowering);
        case ND_BINARY:  return lower_binary_expression(node, lowering);
        case ND_ID:      return lower_id_expression(node, lowering);
        case ND_ASSIGN:  return lower_assignment_expression(node, lowering);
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
    IRValue value = lower_expression(node->ret.value, lowering);
    ir_build_return(&lowering->builder, value);
}

static void lower_expression_statement(Node *node, Lowering *lowering) {
    lower_expression(node, lowering);
}

static void lower_statement(Node *node, Lowering *lowering) {
    switch (node->kind) {
        case ND_BLOCK:  lower_block_statement(node, lowering);      break;
        case ND_INTEGER:
        case ND_UNARY:
        case ND_BINARY:
        case ND_ID:
        case ND_ASSIGN: lower_expression_statement(node, lowering); break;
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
    assert(node->kind == ND_FUNCTION);
    IRFunction *function = arena_alloc(arena, sizeof(IRFunction));
    *function            = (IRFunction){
        .type   = IR_I32, /* TODO: get type from function node */
        .name   = node->function.name.lexeme,
        .length = node->function.name.length,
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