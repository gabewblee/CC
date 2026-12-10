#pragma once

#include <arena.h>
#include <frontend/ast.h>
#include <ir/ir.h>

/**
 * ir_lower() - Lowers @node to an IR function.
 * @arena: The arena to allocate memory from.
 * @node: The AST node to lower.
 * Returns: The lowered IR function.
 */
IRFunction *ir_lower(Arena *arena, ASTNode *node);