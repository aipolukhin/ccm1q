/* 00493930. The first two derivation kinds are packed in the header.
 * Further kinds tag the high nibble of each derivation's first word. */
#include "ccm1q_raw.h"

extern unsigned int member_pointer_index __asm__("DAT_004be88c");
int __cdecl read_type_derivation_word(const SdsObjectRecordHeader *header, const unsigned int *words, int derivation_index, unsigned int *value) __asm__("FUN_00493930");

static int derivation_word_count(unsigned int kind);

int __cdecl read_type_derivation_word(const SdsObjectRecordHeader *header,
    const unsigned int *words, int derivation_index, unsigned int *value)
{
    enum { KIND_MASK = 7, FIRST_KIND_SHIFT = 8, SECOND_KIND_SHIFT = 11,
           EXTRA_DERIVATIONS = 0x4000 };
    const unsigned int payload_mask = 0x8fffffffu;
    *value = 0;
    member_pointer_index = 0;
    unsigned int flags = header->encoding_flags;
    unsigned int kind = (flags >> FIRST_KIND_SHIFT) & KIND_MASK;
    int word_index = 0;

    if (derivation_index != 0) {
        word_index = derivation_word_count(kind);
        kind = (flags >> SECOND_KIND_SHIFT) & KIND_MASK;
        if (derivation_index != 1) {
            word_index += derivation_word_count(kind);
            kind = 0;
            if (flags & EXTRA_DERIVATIONS) {
                for (int index = 2; word_index < header->word_count; ++index) {
                    kind = (words[word_index] >> 28) & KIND_MASK;
                    if (!kind || index == derivation_index)
                        break;
                    int width = derivation_word_count(kind);
                    word_index += width ? width : 1;
                    kind = 0;
                }
            }
        }
    }

    if (derivation_word_count(kind) && word_index < header->word_count) {
        *value = words[word_index] & payload_mask;
        if (word_index + 1 < header->word_count)
            member_pointer_index = words[word_index + 1] & payload_mask;
    }
    return kind;
}

static int derivation_word_count(unsigned int kind)
{
    if (kind == 1)
        return 2;
    return kind == 2 || kind == 3;
}
