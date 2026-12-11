/* 00493e69 reads the pair written by add_register_words (00493d40). */
#include "ccm1q_raw.h"

extern int __cdecl read_object_trailing_words(const SdsObjectRecordHeader *header, const unsigned int *words, unsigned int *trailing, int count) __asm__("FUN_00493e9d");
unsigned int __cdecl read_object_register_words(const SdsObjectRecordHeader *header, const unsigned int *words, unsigned int *frame_word, unsigned int *registers_word) __asm__("FUN_00493e69");

unsigned int __cdecl read_object_register_words(const SdsObjectRecordHeader *header,
    const unsigned int *words, unsigned int *frame_word, unsigned int *registers_word)
{
    unsigned int trailing[2];
    read_object_trailing_words(header, words, trailing, 2);
    *frame_word = trailing[0];
    *registers_word = trailing[1];
    return trailing[1];
}
