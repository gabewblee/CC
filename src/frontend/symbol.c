#include <assert.h>
#include <frontend/symbol.h>
#include <string.h>

/**************************************************
 * Helpers
 **************************************************/

static Symbol *scope_get(Scope *scope, Token name) {
    for (Symbol *symbol = scope->symbols; symbol; symbol = symbol->next) {
        if (symbol->name.length == name.length && memcmp(symbol->name.lexeme, name.lexeme, name.length) == 0)
            return symbol;
    }

    return NULL;
}

/**************************************************
 * Public
 **************************************************/

Symbol *symbol_table_put(SymbolTable *table, Type *type, Token name) {
    assert(table);
    assert(type);
    assert(name.kind == TK_ID);
    if (symbol_table_get_from_current(table, name)) return NULL;
    Symbol *symbol = arena_alloc(table->arena, sizeof(Symbol));
    *symbol        = (Symbol){.type = type, .name = name, .next = table->scope->symbols};
    table->scope->symbols = symbol;
    return symbol;
}

Symbol *symbol_table_get(SymbolTable *table, Token name) {
    assert(table);
    assert(name.kind == TK_ID);
    for (Scope *scope = table->scope; scope; scope = scope->parent) {
        Symbol *symbol = scope_get(scope, name);
        if (symbol) return symbol;
    }

    return NULL;
}

Symbol *symbol_table_get_from_current(SymbolTable *table, Token name) {
    assert(table);
    assert(table->scope);
    assert(name.kind == TK_ID);
    return scope_get(table->scope, name);
}

void symbol_table_enter_scope(SymbolTable *table) {
    assert(table);
    Scope *scope = arena_alloc(table->arena, sizeof(Scope));
    *scope       = (Scope){.parent = table->scope};
    table->scope = scope;
}

void symbol_table_exit_scope(SymbolTable *table) {
    assert(table);
    assert(table->scope);
    table->scope = table->scope->parent;
}

void symbol_table_init(SymbolTable *table, Arena *arena) {
    assert(table);
    assert(arena);
    *table = (SymbolTable){.arena = arena};
}
