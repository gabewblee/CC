#pragma once

typedef enum {
    TYPE_VOID, /* "void" */
    TYPE_INT,  /* "int"  */
} TypeKind;

/**
 * struct Type - Represents a type.
 * @kind: The type kind. One of TYPE_*.
 */
typedef struct {
    TypeKind kind;
} Type;