/* 00493c4d. The optional name starts with its length in words. The bytes
 * are stored most significant first, and omitted tail words represent zeros. */
#include "ccm1q_raw.h"

extern int __cdecl encoded_word_count(const SdsObjectRecordHeader *header, const unsigned int *words) __asm__("FUN_004937a0");
int __cdecl read_encoded_object_name(const SdsObjectRecordHeader *header, const unsigned int *words, unsigned char *name) __asm__("FUN_00493c4d");

int __cdecl read_encoded_object_name(const SdsObjectRecordHeader *header,
    const unsigned int *words, unsigned char *name)
{
    enum { HAS_ENCODED_NAME = 0x8000 };
    if (!(header->encoding_flags & HAS_ENCODED_NAME))
        return -1;

    int word_index = encoded_word_count(header, words);
    if (word_index >= header->word_count)
        return 0;

    int name_bytes = (int)(words[word_index++] << 2);
    for (int offset = 0; offset < name_bytes; offset += 4) {
        unsigned int packed = 0;
        if (word_index < header->word_count)
            packed = words[word_index++];
        unsigned int serialized = __builtin_bswap32(packed);
        __builtin_memcpy(name + offset, &serialized, sizeof(serialized));
    }
    return name_bytes;
}
