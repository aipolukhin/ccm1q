/* Clear the object record's encoding flags and word count. */
#include "compiler_abi.h"

SdsObjectRecordHeader *reset_object_record_encoding(SdsObjectRecordHeader *header)
{
    header->encoding_flags = 0;
    header->word_count = 0;
    return header;
}
