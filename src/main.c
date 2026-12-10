#include <stdio.h>
#include <stdlib.h>

#include "arena.h"
#include "error.h"
#include "frontend/lexer.h"
#include "frontend/parser.h"
#include "frontend/semantic.h"
#include "ir/lowering.h"
#include "ir/emitter.h"

static char *read_file(Arena *arena, const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) fatalf("could not open '%s'", path);
    if (fseek(file, 0, SEEK_END) != 0) fatalf("could not seek '%s'", path);

    long size = ftell(file);
    if (size < 0) fatalf("could not determine file size");

    rewind(file);

    char *source = arena_alloc(arena, (size_t)size + 1);
    if (fread(source, 1, (size_t)size, file) != (size_t)size) fatalf("could not read '%s'", path);
    source[size] = '\0';
    
    fclose(file);
    return source;
}

int main(int argc, char **argv) {
    if (argc != 2) fatalf("usage: %s <source.c>", argv[0]);
    
    Arena arena;
    arena_init(&arena);
    char *source = read_file(&arena, argv[1]);

    Lexer lexer;
    lexer_init(&lexer, source);

    Parser parser;
    parser_init(&parser, &arena, &lexer);
    ASTNode *ast = parser_parse(&parser);

    Semantic semantic;
    semantic_init(&semantic, &arena);
    semantic_analyze(&semantic, ast);

    IRFunction *ir = ir_lower(&arena, ast);
    ir_emit(stdout, ir);

    arena_free(&arena);
    return 0;
}