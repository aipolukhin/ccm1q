#ifndef CCM1Q_SCANNER_TEXT_H
#define CCM1Q_SCANNER_TEXT_H

enum { SCANNER_TOKEN_BYTES = 56, SCANNER_IDENTIFIER_BYTES = 256 };

typedef struct SdsTokenTextFragment {
    const struct SdsTokenTextFragment *next;
    char text[];
} SdsTokenTextFragment;

typedef struct SdsScannedTokenText {
    unsigned short code;
    unsigned short text_length;
    int position;
    unsigned short starts_line;
    unsigned short reserved;
    const SdsTokenTextFragment *suffix;
    char text[];
} SdsScannedTokenText;

_Static_assert(__builtin_offsetof(SdsScannedTokenText, text_length) == 2, "token text length");
_Static_assert(__builtin_offsetof(SdsScannedTokenText, position) == 4, "token position");
_Static_assert(__builtin_offsetof(SdsScannedTokenText, starts_line) == 8, "token line flag");
_Static_assert(__builtin_offsetof(SdsScannedTokenText, suffix) == 12, "token text continuation");
_Static_assert(sizeof(SdsScannedTokenText) == 16, "token inline text offset");

typedef union SdsTokenBuffer {
    SdsScannedTokenText token;
    unsigned int words[SCANNER_TOKEN_BYTES / sizeof(unsigned int)];
} SdsTokenBuffer;

_Static_assert(sizeof(SdsTokenBuffer) == SCANNER_TOKEN_BYTES, "scanner token buffer");

#ifndef CCM1Q_DATA_SECTION
extern SdsScannedTokenText *scanned_token;
extern SdsScannedTokenText *spare_token;
#endif
extern SdsScannedTokenText *current_token;
extern char *token_text_cursor;
extern int token_text_room;

SdsScannedTokenText *start_token(SdsScannedTokenText *token, int line);
char *finish_token_text(short code);
unsigned int token_decimal_value(const SdsScannedTokenText *token, unsigned int limit);
char spill_token_text(char byte);

static inline void append_token_text_byte(char byte)
{
    ++current_token->text_length;
    if (--token_text_room)
        *token_text_cursor++ = byte;
    else
        spill_token_text(byte);
}

void copy_number_token_text(void);

#endif
