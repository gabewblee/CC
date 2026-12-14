#pragma once

#include <stddef.h>
#include <stdint.h>

typedef enum {
    IR_I1,  /* "i1"  */
    IR_I32, /* "i32" */
    IR_PTR, /* "ptr" */
} IRTypeKind;

typedef enum {
    IR_CONST,
    IR_TMP,
} IRValueKind;

/**
 * struct IRValue - Represents an IR value.
 * @type: The IR value type. IR_I1, IR_I32, or IR_PTR.
 * @kind: The IR value kind. IR_CONST or IR_TMP.
 * @constant: The IR constant value.
 * @temporary: The IR temporary value.
 */
typedef struct {
    IRTypeKind  type;
    IRValueKind kind;
    union {
        int32_t constant;
        size_t  temporary;
    };
} IRValue;

typedef enum {
    /* Memory */
    IR_ALLOCA, /* "alloca" */
    IR_LOAD,   /* "load"   */
    IR_STORE,  /* "store"  */

    /* Expressions */
    IR_ADD,    /* "add"    */
    IR_SUB,    /* "sub"    */
    IR_MUL,    /* "mul"    */
    IR_DIV,    /* "div"    */
    IR_MOD,    /* "mod"    */
    IR_XOR,    /* "xor"    */

    /* Comparisons */
    IR_EQ,     /* "eq"     */
    IR_NE,     /* "ne"     */
    IR_LT,     /* "lt"     */
    IR_LE,     /* "le"     */
    IR_GT,     /* "gt"     */
    IR_GE,     /* "ge"     */

    /* Branches */
    IR_BR,     /* "br"     */
    IR_CONDBR, /* "br"     */

    /* Conversions */
    IR_ZEXT,   /* "zext"   */

    /* Statements */
    IR_RETURN, /* "ret"    */
} IROpcodeKind;

typedef struct IRInstruction IRInstruction;
typedef struct IRBlock IRBlock;

/**
 * struct IRInstruction - Represents an IR instruction.
 * @opcode: The IR instruction opcode.
 * @next: The next IR instruction in the block.
 * @alloca: The alloca instruction data.
 * @load: The load instruction data.
 * @store: The store instruction data.
 * @binary: The binary or comparison instruction data.
 * @cast: The conversion instruction data.
 * @ret: The return instruction data.
 * @br: The branch instruction data.
 * @condbr: The conditional branch instruction data.
 */
struct IRInstruction {
    IROpcodeKind   opcode;
    IRInstruction *next;
    union {
        /* Memory */
        struct {
            IRTypeKind type;
            IRValue    destination;
        } alloca;
        
        struct {
            IRValue destination;
            IRValue address;
        } load;
        
        struct {
            IRValue value;
            IRValue address;
        } store;

        /* Expressions */
        struct {
            IRValue destination;
            IRValue left;
            IRValue right;
        } binary;

        /* Conversions */
        struct {
            IRValue destination;
            IRValue value;
        } cast;

        /* Statements */
        struct {
            IRValue value;
        } ret;

        struct {
            IRBlock *target;
        } br;

        struct {
            IRValue  condition;
            IRBlock *then;
            IRBlock *otherwise;
        } condbr;
    };
};

/**
 * struct IRBlock - Represents an IR block.
 * @id: The block id.
 * @first: The first IR instruction. NULL if empty.
 * @last: The last IR instruction. NULL if empty.
 * @next: The next IR block. NULL if last.
 */
struct IRBlock {
    size_t         id;
    IRInstruction *first;
    IRInstruction *last;
    IRBlock       *next;
};

/**
 * struct IRFunction - Represents an IR function.
 * @type: The function return type.
 * @name: The function name.
 * @length: The function name length.
 * @entry: The function entry block.
 */
typedef struct {
    IRTypeKind  type;
    const char *name;
    size_t      length;
    IRBlock    *entry;
} IRFunction;

/**
 * struct IRModule - Represents an IR module.
 * @function: The module function. NULL if empty.
 */
typedef struct {
    IRFunction *function;
} IRModule;

/**
 * ir_append() - Appends @instruction to @block.
 * @block: The block to append to.
 * @instruction: The instruction to append.
 */
void ir_append(IRBlock *block, IRInstruction *instruction);