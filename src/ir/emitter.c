#include <error.h>
#include <inttypes.h>
#include <ir/emitter.h>
#include <stdio.h>

static const char *opcode(IROpcodeKind opcode) {
    switch (opcode) {
        case IR_ALLOCA: return "alloca";
        case IR_LOAD:   return "load";
        case IR_STORE:  return "store";
        case IR_ADD:    return "add";
        case IR_SUB:    return "sub";
        case IR_MUL:    return "mul";
        case IR_DIV:    return "sdiv";
        case IR_MOD:    return "srem";
        case IR_RETURN: return "ret";
        default:        fatalf("error: opcode(): invalid IR opcode");
    }
}

static const char *typing(IRTypeKind type) {
    switch (type) {
        case IR_I32: return "i32";
        case IR_PTR: return "ptr";
        default:     fatalf("error: typing(): invalid IR type");
    }
}

static void emit_value(FILE *out, IRValue value) {
    switch (value.kind) {
        case IR_CONST: fprintf(out, "%" PRId32, value.constant); break;
        case IR_TMP:   fprintf(out, "%%%zu", value.temporary);   break;
        default:       fatalf("error: emit_value(): invalid IR value");
    }
}

static void emit_instruction(FILE *out, const IRInstruction *instruction) {
    switch (instruction->opcode) {
        case IR_ALLOCA: {
            fprintf(out, "    ");
            emit_value(out, instruction->alloca.destination);
            fprintf(out, " = %s %s\n", opcode(instruction->opcode), typing(instruction->alloca.type));
            break;
        }
        
        case IR_LOAD: {
            fprintf(out, "    ");
            emit_value(out, instruction->load.destination);
            fprintf(out, " = %s %s, %s ", opcode(instruction->opcode), typing(instruction->load.destination.type), typing(instruction->load.address.type));
            emit_value(out, instruction->load.address);
            fputc('\n', out);
            break;
        }
        
        case IR_STORE: {
            fprintf(out, "    %s %s ", opcode(instruction->opcode), typing(instruction->store.value.type));
            emit_value(out, instruction->store.value);
            fprintf(out, ", %s ", typing(instruction->store.address.type));
            emit_value(out, instruction->store.address);
            fputc('\n', out);
            break;
        }

        case IR_ADD:
        case IR_SUB:
        case IR_MUL:
        case IR_DIV:
        case IR_MOD: {
            fprintf(out, "    ");
            emit_value(out, instruction->binary.destination);
            fprintf(out, " = %s %s ", opcode(instruction->opcode), typing(instruction->binary.destination.type));
            emit_value(out, instruction->binary.left);
            fprintf(out, ", ");
            emit_value(out, instruction->binary.right);
            fputc('\n', out);
            break;
        }
        
        case IR_RETURN: {
            IRValue value = instruction->ret.value;
            fprintf(out, "    %s %s ", opcode(instruction->opcode), typing(value.type));
            emit_value(out, value);
            fputc('\n', out);
            break;
        }

        default:
            fatalf("error: emit_instruction(): invalid IR instruction");
    }
}

void ir_emit(FILE *out, const IRFunction *function) {
    fprintf(out, "define %s @", typing(function->type));
    fwrite(function->name, 1, function->length, out);
    fprintf(out, "() {\nentry:\n");
    for (const IRInstruction *instruction = function->entry->first; instruction; instruction = instruction->next) emit_instruction(out, instruction);
    fprintf(out, "}\n");
}