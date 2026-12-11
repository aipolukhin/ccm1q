/* 00493d75. Append trailing object words after the encoded type and optional name. */
#include "ccm1q_raw.h"

extern int __cdecl encoded_record_words(const SdsObjectRecordHeader *header,
                                         const unsigned int *words) __asm__("FUN_004938d2");
int __cdecl append_record_words(SdsObjectRecordHeader *header, unsigned int *words,
                                const unsigned int *extra_words, int extra_count) __asm__("FUN_00493d75");

/* O(p + n) time for p padding and n appended words, with O(1) extra space. */
int __cdecl append_record_words(SdsObjectRecordHeader *header, unsigned int *words,
                                const unsigned int *extra_words, int extra_count)
{
    enum { RECORD_WORD_LIMIT = 64 };
    if (encoded_record_words(header, words) + extra_count > RECORD_WORD_LIMIT)
        return 0;

    /* Capacity is checked before dropping optional zero tail words. */
    while (extra_count && !extra_words[extra_count - 1])
        --extra_count;
    if (extra_count)
    {
        int padding = encoded_record_words(header, words) - header->word_count;
        while (padding--)
            words[header->word_count++] = 0;
        for (int index = 0; index < extra_count; ++index)
            words[header->word_count++] = extra_words[index];
    }
    return 1;
}
