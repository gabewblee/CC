#pragma once

#include <ir/ir.h>
#include <stdio.h>

/**
 * ir_emit() - Emits @function to @out.
 * @out: The output stream to emit to.
 * @function: The function to emit.
 */
void ir_emit(FILE *out, const IRFunction *function);