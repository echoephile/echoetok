#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#define ECHOETOK_IMPL
#include "echoetok.h"

int main(int argc, char** argv) {
    FILE* f = fopen("example.c", "r");
    fseek(f, 0, SEEK_END);
    int64_t length = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* source = calloc((size_t)length + 1, sizeof *source);
    fread(source, (size_t)length + 1, 1, f);
    fclose(f);

    etok_lexer lexer = {0};
    etok_lexer_init(&lexer, "example.c", source);
    etok_token token = {0};
    while (token = etok_lexer_read(&lexer), token.kind != ETOK_EOF) {
        fprintf(stderr, "%s(%"PRIi64",%"PRIi64"): [%d]: %.*s\n",
            token.source_name, token.line, token.column, token.kind,
            (int)(token.end - token.begin), token.begin);
    }

    free(source);
    return 0;
}
