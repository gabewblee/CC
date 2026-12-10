#pragma once

#include <stddef.h>
#include <stdint.h>

typedef enum {
    IR_I32, /* "i32" */
} IRTypeKind;

typedef enum {
    IR_CONST,
    IR_TMP,
} IRValueKind;

/**
 * struct IRValue - Represents an IR value.
 * @kind: The IR value kind.
 * @type: The IR value type.
 * @constant: The IR constant value.
 */
typedef struct {
    IRValueKind kind;
    IRTypeKind  type;
    union {
        int32_t constant;
        size_t  temporary;
    };
} IRValue;

typedef enum {
    /* Expressions */
    IR_ADD,    /* "add" */
    IR_SUB,    /* "sub" */
    IR_MUL,    /* "mul" */
    IR_DIV,    /* "div" */
    IR_MOD,    /* "mod" */

    /* Statements */
    IR_RETURN, /* "ret" */
} IROpcodeKind;

typedef struct IRInstruction IRInstruction;

/**
 * struct IRInstruction - Represents an IR instruction.
 * @opcode: The IR instruction opcode.
 * @next: The next IR instruction in the block.
 * @binary: The binary instruction data.
 * @ret: The return instruction data.
 */
struct IRInstruction {
    IROpcodeKind   opcode;
    IRInstruction *next;
    union {
        /* Expressions */
        struct {
            IRValue destination;
            IRValue left;
            IRValue right;
        } binary;

        /* Statements */
        struct {
            IRValue value;
        } ret;
    };
};

/**
 * struct IRBlock - Represents an IR block.
 * @first: The first block IR instruction.
 * @last: The last block IR instruction.
 */
typedef struct {
    IRInstruction *first;
    IRInstruction *last;
} IRBlock;

/**
 * struct IRFunction - Represents an IR function.
 * @name: The function name.
 * @length: The function name length.
 * @type: The function return type.
 * @entry: The function entry block.
 */
typedef struct {
    const char *name;
    size_t      length;
    IRTypeKind  type;
    IRBlock    *entry;
} IRFunction;

/**
 * struct IRModule - Represents an IR module.
 * @function: The module function.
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