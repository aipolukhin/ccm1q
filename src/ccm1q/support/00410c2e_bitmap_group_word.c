/* 00410c2e. Read a whole 32-bit word across the bitmap's chunks. */
#include "ccm1q_raw.h"
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
unsigned int __cdecl bitmap_group_word(const SdsBitmapChunkCandidate *, unsigned int) __asm__("FUN_00410c2e");

/* O(c) time for c visited chunks, O(1) auxiliary space. */
unsigned int __cdecl bitmap_group_word(const SdsBitmapChunkCandidate *chunk, unsigned int group)
{
    while (chunk) {
        if (group < chunk->word_count) {
            unsigned int word;
            const unsigned char *start = (const unsigned char *)chunk
                                         + __builtin_offsetof(SdsBitmapChunkCandidate, first_word);
            __builtin_memcpy(&word, start + group * sizeof(word), sizeof(word));
            return word;
        }
        group -= chunk->word_count;
        chunk = chunk->next;
    }
    ccm_template_error("bv_group");
    return 0;
}
