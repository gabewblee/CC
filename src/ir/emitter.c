#include <error.h>
#include <inttypes.h>
#include <ir/emitter.h>
#include <stdio.h>

static const char *emit_opcode(IROpcodeKind opcode) {
    switch (opcode) {
        case IR_ALLOCA: return "alloca";
        case IR_LOAD:   return "load";
        case IR_STORE:  return "store";
        case IR_ADD:    return "add";
        case IR_SUB:    return "sub";
        case IR_MUL:    return "mul";
        case IR_DIV:    return "sdiv";
        case IR_MOD:    return "srem";
        case IR_XOR:    return "xor";
        case IR_EQ:     return "icmp eq";
        case IR_NE:     return "icmp ne";
        case IR_LT:     return "icmp slt";
        case IR_LE:     return "icmp sle";
        case IR_GT:     return "icmp sgt";
        case IR_GE:     return "icmp sge";
        case IR_BR:
        case IR_CONDBR: return "br";
        case IR_ZEXT:   return "zext";
        case IR_RETURN: return "ret";
        default:        fatalf("error: emit_opcode(): invalid IR opcode");
    }
}

static const char *emit_type(IRTypeKind type) {
    switch (type) {
        case IR_I1:  return "i1";
        case IR_I32: return "i32";
        case IR_PTR: return "ptr";
        default:     fatalf("error: emit_type(): invalid IR type");
    }
}

static void emit_value(FILE *out, IRValue value) {
    switch (value.kind) {
        case IR_CONST: fprintf(out, "%" PRId32, value.constant); break;
        case IR_TMP:   fprintf(out, "%%%zu", value.temporary);   break;
        default:       fatalf("error: emit_value(): invalid IR value");
    }
}

static void emit_block(FILE *out, const IRBlock *block, const IRBlock *entry) {
    if (block == entry) fprintf(out, "entry");
    else fprintf(out, "b%zu", block->id);
}

static void emit_instruction(FILE *out, const IRInstruction *instruction, const IRBlock *entry) {
    switch (instruction->opcode) {
        case IR_ALLOCA: {
            fprintf(out, "    ");
            emit_value(out, instruction->alloca.destination);
            fprintf(out, " = %s %s\n", emit_opcode(instruction->opcode), emit_type(instruction->alloca.type));
            break;
        }
        
        case IR_LOAD: {
            fprintf(out, "    ");
            emit_value(out, instruction->load.destination);
            fprintf(out, " = %s %s, %s ", emit_opcode(instruction->opcode), emit_type(instruction->load.destination.type), emit_type(instruction->load.address.type));
            emit_value(out, instruction->load.address);
            fputc('\n', out);
            break;
        }
        
        case IR_STORE: {
            fprintf(out, "    %s %s ", emit_opcode(instruction->opcode), emit_type(instruction->store.value.type));
            emit_value(out, instruction->store.value);
            fprintf(out, ", %s ", emit_type(instruction->store.address.type));
            emit_value(out, instruction->store.address);
            fputc('\n', out);
            break;
        }

        case IR_ADD:
        case IR_SUB:
        case IR_MUL:
        case IR_DIV:
        case IR_MOD:
        case IR_XOR: {
            fprintf(out, "    ");
            emit_value(out, instruction->binary.destination);
            fprintf(out, " = %s %s ", emit_opcode(instruction->opcode), emit_type(instruction->binary.destination.type));
            emit_value(out, instruction->binary.left);
            fprintf(out, ", ");
            emit_value(out, instruction->binary.right);
            fputc('\n', out);
            break;
        }

        case IR_EQ:
        case IR_NE:
        case IR_LT:
        case IR_LE:
        case IR_GT:
        case IR_GE: {
            fprintf(out, "    ");
            emit_value(out, instruction->binary.destination);
            fprintf(out, " = %s %s ", emit_opcode(instruction->opcode), emit_type(instruction->binary.left.type));
            emit_value(out, instruction->binary.left);
            fprintf(out, ", ");
            emit_value(out, instruction->binary.right);
            fputc('\n', out);
            break;
        }

        case IR_BR: {
            fprintf(out, "    %s label %%", emit_opcode(instruction->opcode));
            emit_block(out, instruction->br.target, entry);
            fputc('\n', out);
            break;
        }

        case IR_CONDBR: {
            fprintf(out, "    %s %s ", emit_opcode(instruction->opcode), emit_type(instruction->condbr.condition.type));
            emit_value(out, instruction->condbr.condition);
            fprintf(out, ", label %%");
            emit_block(out, instruction->condbr.then, entry);
            fprintf(out, ", label %%");
            emit_block(out, instruction->condbr.otherwise, entry);
            fputc('\n', out);
            break;
        }

        case IR_ZEXT: {
            fprintf(out, "    ");
            emit_value(out, instruction->cast.destination);
            fprintf(out, " = %s %s ", emit_opcode(instruction->opcode), emit_type(instruction->cast.value.type));
            emit_value(out, instruction->cast.value);
            fprintf(out, " to %s\n", emit_type(instruction->cast.destination.type));
            break;
        }

        case IR_RETURN: {
            IRValue value = instruction->ret.value;
            fprintf(out, "    %s %s ", emit_opcode(instruction->opcode), emit_type(value.type));
            emit_value(out, value);
            fputc('\n', out);
            break;
        }

        default:
            fatalf("error: emit_instruction(): invalid IR instruction");
    }
}

void ir_emit(FILE *out, const IRFunction *function) {
    fprintf(out, "define %s @", emit_type(function->type));
    fwrite(function->name, 1, function->length, out);
    fprintf(out, "() {\n");
    for (const IRBlock *block = function->entry; block; block = block->next) {
        if (block != function->entry) fputc('\n', out);
        emit_block(out, block, function->entry);
        fprintf(out, ":\n");
        if (!block->first && block != function->entry) fprintf(out, "    unreachable\n");
        for (const IRInstruction *instruction = block->first; instruction; instruction = instruction->next) emit_instruction(out, instruction, function->entry);
    }

    fprintf(out, "}\n");
}