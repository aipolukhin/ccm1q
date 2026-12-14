#ifndef CCM1Q_INLINE_ASSEMBLY_H
#define CCM1Q_INLINE_ASSEMBLY_H

#include "../compiler_records.h"

enum SdsAsmPieceKind {
    SDS_ASM_LITERAL_TEXT = 1,
    SDS_ASM_SYMBOL_REFERENCE = 2
};

enum { SDS_ASM_TEXT_LIMIT = 57 };

struct SdsAsmTextRecord {
    SdsAsmTextRecord *next;
    unsigned char length;
    char raw_mode;
    unsigned char kind;
    union {
        char text[SDS_ASM_TEXT_LIMIT + 1];
        SdsSymbol *symbol;
    };
};

_Static_assert(__builtin_offsetof(SdsAsmTextRecord, raw_mode) == 5
               && __builtin_offsetof(SdsAsmTextRecord, text) == 8
               && sizeof(SdsAsmTextRecord) == 68, "inline assembly record");

typedef struct SdsFrameOffsetSyntax {
    const char *local_equate_prefix;
    const char *local_equate_suffix;
    const char *argument_equate_prefix;
    const char *argument_equate_suffix;
    const char *negative_operand_prefix;
    const char *negative_operand_suffix;
    const char *nonnegative_operand_prefix;
    const char *nonnegative_operand_suffix;
} SdsFrameOffsetSyntax;

_Static_assert(sizeof(SdsFrameOffsetSyntax) == 32 &&
               __builtin_offsetof(SdsFrameOffsetSyntax, negative_operand_prefix) == 16,
               "frame offset syntax layout");

extern SdsFrameOffsetSyntax a6_frame_offset_syntax;
extern SdsFrameOffsetSyntax a7_frame_offset_syntax;

SdsAsmTextRecord *allocate_asm_text_record(void);
SdsAsmTextRecord *new_asm_text_record(char raw_mode);
SdsAsmTextRecord *append_asm_text_char(SdsAsmTextRecord *record, char character);
SdsAsmTextRecord *split_asm_text_record(SdsAsmTextRecord *record, SdsSymbol *symbol);
void terminate_counted_text(SdsAsmTextRecord *record);
SdsAction *add_asm_action(int block, SdsAsmTextRecord *first, SdsAsmTextRecord *last);
void genasm(const SdsAsmTextRecord *pieces, unsigned int event_index);
void genasm_put_raw(const char *text, unsigned char *written, unsigned char *begun, char raw_mode);

#endif
