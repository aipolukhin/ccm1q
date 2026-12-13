#include "compiler_abi.h"
#include "object_type_encoding.h"

int add_type_base_word(SdsObjectRecordHeader *header, unsigned int *words,
                       unsigned short kind_qualifiers, unsigned int base_word)
{
  header->encoding_flags |= kind_qualifiers;
  unsigned int base_kind = kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  int extended_modes = (header->encoding_flags & OBJECT_TYPE_EXTENDED_MODES) != 0;

  if ( (base_kind >= 9 && base_kind <= 12) || extended_modes )
  {
    if ( header->word_count >= OBJECT_TYPE_WORD_LIMIT )
      return 0;
    if ( base_word || extended_modes )
      words[header->word_count++] = base_word;
  }
  else
  {
    unsigned int first_mode = (header->encoding_flags >> OBJECT_TYPE_FIRST_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK;
    unsigned int second_mode = (header->encoding_flags >> OBJECT_TYPE_SECOND_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK;
    unsigned int trailing_mode_words = object_type_mode_words(second_mode);
    if ( trailing_mode_words && !words[header->word_count - 1] )
    {
      --header->word_count;
      trailing_mode_words = 0;
    }
    if ( !trailing_mode_words && object_type_mode_words(first_mode) && !words[header->word_count - 1] )
      --header->word_count;
  }
  return 1;
}
