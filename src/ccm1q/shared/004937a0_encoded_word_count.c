/* 004937a0. Count the words occupied by the encoded object type. */
#include "ccm1q_raw.h"

int __cdecl encoded_word_count(const SdsObjectRecordHeader *header,
                                 const unsigned int *words) __asm__("FUN_004937a0");

/* O(n) time for n present words and O(1) additional space. */
int __cdecl encoded_word_count(const SdsObjectRecordHeader *header, const unsigned int *words)
{
    unsigned int flags = header->encoding_flags;
    unsigned int low_mode = (flags >> 8) & 7;
    unsigned int high_mode = (flags >> 11) & 7;
    int low_mode_words = low_mode == 1 ? 2 : low_mode == 2 || low_mode == 3;
    int high_mode_words = high_mode == 1 ? 2 : high_mode == 2 || high_mode == 3;
    int word_total = low_mode_words + high_mode_words;
    unsigned int base_kind = flags & 0x0f;

    if ((base_kind >= 9 && base_kind <= 12) || (flags & 0x4000))
    {
        while (word_total < header->word_count && ((words[word_total] >> 28) & 7))
            ++word_total;
        /* Include the base word even when it was omitted from storage. */
        ++word_total;
    }
    return word_total;
}
