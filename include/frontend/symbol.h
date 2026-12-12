#pragma once

#include <arena.h>
#include <frontend/lexer.h>
#include <frontend/type.h>

typedef struct Symbol Symbol;
typedef struct Scope Scope;

/**
 * struct Symbol - Represents a symbol.
 * @type: The symbol type. One of TYPE_*.
 * @name: The symbol name. Token kind must be TK_ID.
 * @next: The next scope symbol. NULL if last.
 */
struct Symbol {
    Type   *type;
    Token   name;
    Symbol *next;
};

/**
 * struct Scope - Represents a scope.
 * @symbols: The scope symbols. NULL if empty.
 * @parent: The parent scope. NULL if root.
 */
struct Scope {
    Symbol *symbols;
    Scope  *parent;
};

/**
 * struct SymbolTable - Represents a symbol table.
 * @arena: The arena to allocate memory from.
 * @scope: The current scope.
 */
typedef struct {
    Arena *arena;
    Scope *scope;
} SymbolTable;

/**
 * symbol_table_put() - Puts a new symbol into @table->scope.
 * @table: The symbol table to put a new symbol into.
 * @type: The symbol type. One of TYPE_*.
 * @name: The symbol name. Token kind must be TK_ID.
 * Returns: The symbol if successful, or NULL otherwise.
 */
Symbol *symbol_table_put(SymbolTable *table, Type *type, Token name);

/**
 * symbol_table_get() - Gets a symbol with name @name from @table.
 * @table: The symbol table to get the symbol from.
 * @name: The symbol name to get. Token kind must be TK_ID.
 * Returns: The symbol if found, NULL otherwise.
 */
Symbol *symbol_table_get(SymbolTable *table, Token name);

/**
 * symbol_table_get_from_current() - Gets a symbol with name @name from @table->scope.
 * @table: The symbol table to get the symbol from.
 * @name: The symbol name to get. Token kind must be TK_ID.
 * Returns: The symbol if found, NULL otherwise.
 */
Symbol *symbol_table_get_from_current(SymbolTable *table, Token name);

/**
 * symbol_table_enter_scope() - Enters a new scope into @table.
 * @table: The symbol table to enter a new scope into.
 */
void symbol_table_enter_scope(SymbolTable *table);

/**
 * symbol_table_exit_scope() - Exits the current scope from @table.
 * @table: The symbol table to exit the current scope from.
 */
void symbol_table_exit_scope(SymbolTable *table);

/**
 * symbol_table_init() - Initializes @table with @arena.
 * @table: The symbol table to initialize.
 * @arena: The arena to initialize with.
 */
void symbol_table_init(SymbolTable *table, Arena *arena);