#ifndef CCM1Q_OBJECT_TYPE_ENCODING_H
#define CCM1Q_OBJECT_TYPE_ENCODING_H

#include "../compiler_records.h"

enum { OBJECT_ENCODED_NAME_CAPACITY = 256 };

#ifndef CCM1Q_DATA_SECTION
extern unsigned char encoded_name_buffer[OBJECT_ENCODED_NAME_CAPACITY];
#endif

int encode_argument_types(const SdsFunctionDescriptor *function, unsigned char *buffer,
                          int offset, int capacity, int require_formals);

enum {
    OBJECT_TYPE_FIRST_MODE_SHIFT = 8,
    OBJECT_TYPE_SECOND_MODE_SHIFT = 11,
    OBJECT_TYPE_MODE_MASK = 7,
    OBJECT_TYPE_EXTENDED_MODES = 0x4000,
    OBJECT_TYPE_WORD_MODE_SHIFT = 28,
    OBJECT_TYPE_WORD_LIMIT = 64
};

enum SdsObjectTypeMode {
    OBJECT_TYPE_MEMBER_POINTER = 1,
    OBJECT_TYPE_ARRAY = 2,
    OBJECT_TYPE_FUNCTION = 3
};

static inline unsigned int object_type_mode_words(unsigned int mode)
{
    return mode == OBJECT_TYPE_MEMBER_POINTER ? 2 : mode == OBJECT_TYPE_ARRAY || mode == OBJECT_TYPE_FUNCTION;
}

int add_type_derivation_word(SdsObjectRecordHeader *header, unsigned int *words,
                             int mode, unsigned int derivation_word);
int add_type_base_word(SdsObjectRecordHeader *header, unsigned int *words,
                       unsigned short kind_qualifiers, unsigned int base_word);

int add_register_words(SdsObjectRecordHeader *header, unsigned int *words,
                       unsigned int frame_word, unsigned int register_word);
void emit_object_record(SdsSymbol *record, int second_pass);

void emit_source_records(void);

#endif
