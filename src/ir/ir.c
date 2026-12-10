#include <ir/ir.h>

void ir_append(IRBlock *block, IRInstruction *instruction) {
    instruction->next = NULL;
    if (block->last) block->last->next = instruction;
    else block->first = instruction;
    block->last = instruction;
}