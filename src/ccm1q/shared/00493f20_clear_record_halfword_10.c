/* 00493f20. Clear the object record's encoding flags and word count. */
#include "ccm1q_raw.h"

SdsObjectRecordHeader *__cdecl clear_record_halfword_10(SdsObjectRecordHeader *header) __asm__("FUN_00493f20");

SdsObjectRecordHeader *__cdecl clear_record_halfword_10(SdsObjectRecordHeader *header)
{
    header->encoding_flags = 0;
    header->word_count = 0;
    return header;
}
