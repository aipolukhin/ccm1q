/* Read a whole 32-bit word across the bitmap's chunks. */
#include "compiler_abi.h"
extern char __cdecl ccm_template_error(const char *);
unsigned int __cdecl bitmap_group_word(const SdsBitmapChunk *, unsigned int);

/* O(c) time for c visited chunks, O(1) auxiliary space. */
unsigned int __cdecl bitmap_group_word(const SdsBitmapChunk *chunk, unsigned int group)
{
    while (chunk) {
        if (group < chunk->word_count) {
            unsigned int word;
            const unsigned char *start = (const unsigned char *)chunk
                                         + __builtin_offsetof(SdsBitmapChunk, first_word);
            __builtin_memcpy(&word, start + group * sizeof(word), sizeof(word));
            return word;
        }
        group -= chunk->word_count;
        chunk = chunk->next;
    }
    ccm_template_error("bv_group");
    return 0;
}
