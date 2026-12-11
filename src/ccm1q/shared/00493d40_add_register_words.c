/* 00493d40. Record the frame word and register-save mask after the encoded type. */
#include "ccm1q_raw.h"

extern int __cdecl append_record_words(SdsObjectRecordHeader *header, unsigned int *words,
                                        const unsigned int *extra_words, int extra_count) __asm__("FUN_00493d75");
int __cdecl add_register_words(SdsObjectRecordHeader *header, unsigned int *words,
                               unsigned int frame_word, unsigned int register_word) __asm__("FUN_00493d40");

int __cdecl add_register_words(SdsObjectRecordHeader *header, unsigned int *words,
                               unsigned int frame_word, unsigned int register_word)
{
    unsigned int extra_words[] = {frame_word, register_word};
    return append_record_words(header, words, extra_words, 2);
}
