/* 004942bc. Store the length and packed bytes of an optional object name. */
#include "ccm1q_raw.h"

extern int __cdecl encoded_word_count(const SdsObjectRecordHeader *header,
                                        const unsigned int *words) __asm__("FUN_004937a0");
int __cdecl add_encoded_name_words(SdsObjectRecordHeader *header, unsigned int *words,
                                    const unsigned char *name, int length) __asm__("FUN_004942bc");

/* O(n + m) time for n name bytes and m stored words, with O(1) extra space. */
int __cdecl add_encoded_name_words(SdsObjectRecordHeader *header, unsigned int *words,
                                    const unsigned char *name, int length)
{
    enum { RECORD_WORD_LIMIT = 64, HAS_ENCODED_NAME = 0x8000 };
    int marker_count = 0;
    for (int cursor = 0; cursor < length;)
    {
        if (name[cursor] & 0x80)
        {
            ++marker_count;
            cursor += 3;
        }
        else
            cursor += 4;
    }

    int base_words = encoded_word_count(header, words);
    int name_words = (length + marker_count + 3) >> 2;
    if (base_words + name_words + 1 > RECORD_WORD_LIMIT)
        return 0;

    int word_index = header->word_count;
    for (; word_index < base_words; ++word_index)
        words[word_index] = 0;
    header->encoding_flags |= HAS_ENCODED_NAME;
    words[word_index++] = name_words;
    for (int cursor = 0; cursor < length;)
    {
        /* A high-bit first byte needs a marker and goes in the next byte. */
        unsigned int packed_word;
        if (name[cursor] & 0x80)
            packed_word = 0x40000000;
        else
            packed_word = (unsigned int)name[cursor++] << 24;
        for (int shift = 16; cursor < length && shift >= 0; shift -= 8)
            packed_word |= (unsigned int)name[cursor++] << shift;
        words[word_index++] = packed_word;
    }
    while (word_index && !words[word_index - 1])
        --word_index;
    header->word_count = word_index;
    return 1;
}
