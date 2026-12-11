/* 00493bba. Aggregate base kinds 9 through 12 carry a reference word. */
#include "ccm1q_raw.h"

extern int __cdecl encoded_word_count(const SdsObjectRecordHeader *header, const unsigned int *words) __asm__("FUN_004937a0");
int __cdecl read_object_base_type(const SdsObjectRecordHeader *header, const unsigned int *words, unsigned int *base_word) __asm__("FUN_00493bba");

int __cdecl read_object_base_type(const SdsObjectRecordHeader *header,
    const unsigned int *words, unsigned int *base_word)
{
    *base_word = 0;
    unsigned int base_kind = header->encoding_flags & 0x0f;
    if (base_kind >= 9 && base_kind <= 12) {
        int base_index = encoded_word_count(header, words) - 1;
        if (base_index < header->word_count)
            *base_word = words[base_index];
    }
    return (unsigned char)header->encoding_flags;
}
