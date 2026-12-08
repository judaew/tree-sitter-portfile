#include "tree_sitter/parser.h"
#include <wctype.h>

enum TokenType {
    CONCAT,
    RAW_BRACED_WORD,
};

static bool scan_raw_braced_word(TSLexer *lexer) {
    while (!lexer->eof(lexer) && iswspace(lexer->lookahead)) {
        lexer->advance(lexer, false);
    }
    if (lexer->lookahead != '{') return false;

    int depth = 0;
    lexer->advance(lexer, false);        // consume opening '{'

    for (;;) {
        if (lexer->eof(lexer)) return false;
        int32_t c = lexer->lookahead;

        if (c == '\\') {
            lexer->advance(lexer, false);
            if (!lexer->eof(lexer)) lexer->advance(lexer, false);
            continue;
        }
        if (c == '{') {
            depth++;
            lexer->advance(lexer, false);
            continue;
        }
        if (c == '}') {
            if (depth == 0) {
                lexer->advance(lexer, false);    // consume closing '}'
                lexer->result_symbol = RAW_BRACED_WORD;
                lexer->mark_end(lexer);
                return true;
            }
            depth--;
            lexer->advance(lexer, false);
            continue;
        }
        lexer->advance(lexer, false);
    }
}

void *tree_sitter_portfile_external_scanner_create() {
    return NULL;
}

bool tree_sitter_portfile_external_scanner_scan(void *payload,
                                                TSLexer *lexer,
                                                const bool *valid_symbols) {
    int32_t c = lexer->lookahead;

    if (valid_symbols[RAW_BRACED_WORD] && scan_raw_braced_word(lexer)) {
        return true;
    }

    if (valid_symbols[CONCAT] &&
        !iswspace(c) &&
        c != ')' &&
        c != ':' &&
        c != '}' &&
        c != ']' &&
        c != ';') {
        lexer->result_symbol = CONCAT;
        return true;
    }

    return false;
}

unsigned tree_sitter_portfile_external_scanner_serialize(void *payload, char *state) {
    return 0;
}

void tree_sitter_portfile_external_scanner_deserialize(void *payload, const char *state, unsigned length){ }

void tree_sitter_portfile_external_scanner_destroy(void *payload) {}
