/* 004938d2. Count the encoded type and the optional encoded name record. */
#include "ccm1q_raw.h"

extern int __cdecl encoded_word_count(const SdsObjectRecordHeader *header, const unsigned int *words) __asm__("FUN_004937a0");
int __cdecl encoded_record_words(const SdsObjectRecordHeader *header,
                                const unsigned int *words) __asm__("FUN_004938d2");

int __cdecl encoded_record_words(const SdsObjectRecordHeader *header, const unsigned int *words)
{
    int word_total = encoded_word_count(header, words);
    if (header->encoding_flags & 0x8000u)
    {
        if (header->word_count > word_total)
            word_total += words[word_total];
        ++word_total;
    }
    return word_total;
}
