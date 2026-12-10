#pragma once

#include <stddef.h>
#include <stdint.h>

typedef enum {
    IR_TYPE_I32, /* "i32" */
} IRTypeKind;

typedef enum {
    IR_VALUE_CONSTANT,
} IRValueKind;

/**
 * struct IRValue - Represents an IR value.
 * @type: The IR value type.
 * @kind: The IR value kind.
 * @constant: The IR constant value.
 */
typedef struct {
    IRTypeKind  type;
    IRValueKind kind;
    union {
        int32_t constant;
    };
} IRValue;

typedef enum {
    IR_OPCODE_RETURN, /* "ret" */
} IROpcodeKind;

typedef struct IRInstruction IRInstruction;

/**
 * struct IRInstruction - Represents an IR instruction.
 * @opcode: The IR instruction opcode.
 * @next: The next IR instruction in the block.
 * @ret: The return instruction data.
 */
struct IRInstruction {
    IROpcodeKind   opcode;
    IRInstruction *next;
    union {
        struct {
            IRValue expression;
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