#include "bitmap.h"

char ccm_template_error(char *message);
extern char str_bv_and_svect[];
extern char str_bv_and_count[];
extern char str_bv_and_dvect[];

void bv_and(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  while (destination) {
    if (!source) {
      ccm_template_error(str_bv_and_svect);
      return;
    }
    if (destination->word_count != source->word_count) {
      ccm_template_error(str_bv_and_count);
      return;
    }
    for (unsigned int word = 0; word < destination->word_count; ++word)
      destination->words[word] &= source->words[word];
    destination = destination->next;
    source = source->next;
  }
  if (source)
    ccm_template_error(str_bv_and_dvect);
}
