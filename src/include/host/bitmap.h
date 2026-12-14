#ifndef CCM1Q_BITMAP_H
#define CCM1Q_BITMAP_H

#include "../compiler_records.h"

SdsBitmapChunk **allocate_bitmap(SdsBitmapChunk **slot, unsigned int words);
int bv_test(const SdsBitmapChunk *chunk, unsigned int bit);
void bv_and(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
int bv_next_set(const SdsBitmapChunk *chunk, int start_bit);
int bv_test_with_word_index(const SdsBitmapChunk *chunk, unsigned int bit, int *chunk_word_index);

#endif
