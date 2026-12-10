#include <error.h>
#include <inttypes.h>
#include <ir/emitter.h>
#include <stdio.h>

static const char *name(IRTypeKind type) {
    switch (type) {
        case IR_TYPE_I32: return "i32";
        default: fatalf("error: name(): invalid IR type");
    }
}

static void emit_value(FILE *out, IRValue value) {
    switch (value.kind) {
        case IR_VALUE_CONSTANT:
            fprintf(out, "%" PRId32, value.constant);
            break;

        default:
            fatalf("error: emit_value(): invalid IR value");
    }
}

static void emit_instruction(FILE *out, const IRInstruction *instruction) {
    switch (instruction->opcode) {
        case IR_OPCODE_RETURN: {
            IRValue expression = instruction->ret.expression;
            fprintf(out, "    ret %s ", name(expression.type));
            emit_value(out, expression);
            fputc('\n', out);
            break;
        }

        default:
            fatalf("error: emit_instruction(): invalid IR instruction");
    }
}

void ir_emit(FILE *out, const IRFunction *function) {
    fprintf(out, "define %s @", name(function->type));
    fwrite(function->name, 1, function->length, out);
    fprintf(out, "() {\nentry:\n");
    for (const IRInstruction *instruction = function->entry->first; instruction; instruction = instruction->next) emit_instruction(out, instruction);
    fprintf(out, "}\n");
}