#include "compiler_abi.h"
#include "object_type_encoding.h"

extern int member_pointer_index;

int add_type_derivation_word(SdsObjectRecordHeader *header, unsigned int *words,
                             int mode, unsigned int derivation_word)
{
  unsigned int first_mode = (header->encoding_flags >> OBJECT_TYPE_FIRST_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK;
  unsigned int second_mode = (header->encoding_flags >> OBJECT_TYPE_SECOND_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK;
  unsigned int word_count = object_type_mode_words(mode);

  if ( first_mode && second_mode )
  {
    if ( !word_count )
      word_count = 1;
    if ( word_count + header->word_count >= OBJECT_TYPE_WORD_LIMIT )
      return 0;
    header->encoding_flags |= OBJECT_TYPE_EXTENDED_MODES;
    unsigned int mode_word = (unsigned int)mode << OBJECT_TYPE_WORD_MODE_SHIFT;
    words[header->word_count++] = derivation_word | mode_word;
    if ( word_count > 1 )
      words[header->word_count++] = (unsigned int)member_pointer_index | mode_word;
    words[header->word_count] = 0;
  }
  else
  {
    unsigned int shift = first_mode ? OBJECT_TYPE_SECOND_MODE_SHIFT : OBJECT_TYPE_FIRST_MODE_SHIFT;
    header->encoding_flags |= (unsigned short)mode << shift;
    if ( word_count )
    {
      words[header->word_count++] = derivation_word;
      if ( word_count > 1 )
        words[header->word_count++] = member_pointer_index;
      words[header->word_count] = 0;
    }
  }
  return 1;
}
