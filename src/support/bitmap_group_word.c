/* Read a whole 32-bit word across the bitmap's chunks. */
#include "compiler_abi.h"

char ccm_template_error(const char *);
unsigned int bitmap_group_word(const SdsBitmapChunk *, unsigned int);

/* O(c) time for c visited chunks, O(1) auxiliary space. */
unsigned int bitmap_group_word(const SdsBitmapChunk *chunk, unsigned int group)
{
    while (chunk) {
        if (group < chunk->word_count)
            return chunk->words[group];
        group -= chunk->word_count;
        chunk = chunk->next;
    }
    ccm_template_error("bv_group");
    return 0;
}
