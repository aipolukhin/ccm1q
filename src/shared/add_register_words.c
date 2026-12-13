/* Record the frame word and register-save mask after the encoded type. */
#include "compiler_abi.h"

extern int __cdecl append_record_words(SdsObjectRecordHeader *header, unsigned int *words,
                                        const unsigned int *extra_words, int extra_count);
int __cdecl add_register_words(SdsObjectRecordHeader *header, unsigned int *words,
                               unsigned int frame_word, unsigned int register_word);

int __cdecl add_register_words(SdsObjectRecordHeader *header, unsigned int *words,
                               unsigned int frame_word, unsigned int register_word)
{
    unsigned int extra_words[] = {frame_word, register_word};
    return append_record_words(header, words, extra_words, 2);
}
