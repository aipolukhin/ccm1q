/* 00493e9d. Read words after the encoded type and optional name.
 * Preserve the original forward copy when the arrays overlap. */
#include "ccm1q_raw.h"

extern int __cdecl encoded_record_words(const SdsObjectRecordHeader *header, const unsigned int *words) __asm__("FUN_004938d2");
int __cdecl read_object_trailing_words(const SdsObjectRecordHeader *header, const unsigned int *words, unsigned int *trailing, int count) __asm__("FUN_00493e9d");

int __cdecl read_object_trailing_words(const SdsObjectRecordHeader *header,
    const unsigned int *words, unsigned int *trailing, int count)
{
    int word_index = encoded_record_words(header, words);
    for (int index = 0; index < count; ++index, ++word_index)
        trailing[index] = word_index < header->word_count ? words[word_index] : 0;
    return count;
}
