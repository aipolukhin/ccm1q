#ifndef CCM1Q_OBJECT_TYPE_ENCODING_H
#define CCM1Q_OBJECT_TYPE_ENCODING_H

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

#endif
