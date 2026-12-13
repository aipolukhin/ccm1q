/* Count the words occupied by the encoded object type. */
#include "compiler_abi.h"
#include "object_type_encoding.h"

int encoded_word_count(const SdsObjectRecordHeader *header,
                                 const unsigned int *words);

/* O(n) time for n present words and O(1) additional space. */
int encoded_word_count(const SdsObjectRecordHeader *header, const unsigned int *words)
{
    unsigned int flags = header->encoding_flags;
    unsigned int first_mode = (flags >> OBJECT_TYPE_FIRST_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK;
    unsigned int second_mode = (flags >> OBJECT_TYPE_SECOND_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK;
    int word_total = object_type_mode_words(first_mode) + object_type_mode_words(second_mode);
    unsigned int base_kind = flags & 0x0f;

    if ((base_kind >= 9 && base_kind <= 12) || (flags & OBJECT_TYPE_EXTENDED_MODES))
    {
        while (word_total < header->word_count && ((words[word_total] >> OBJECT_TYPE_WORD_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK))
            ++word_total;
        /* Include the base word even when it was omitted from storage. */
        ++word_total;
    }
    return word_total;
}
