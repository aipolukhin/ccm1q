/* 004857fe derivation_payload_at (READ: IDA. Read an indexed derivation payload with the original count limit, first-entry marker, and negative direct-table index encoding.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
unsigned int __cdecl derivation_payload_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_004857fe");

unsigned int __cdecl derivation_payload_at(SdsTypeHeaderCandidate *type_header, int index)
{
    if (type_header->derivation_count <= index)
        return 0;
    if (!index)
        return ccm_function_descriptor(type_header);

    const int table_index = type_header->derivation_index >= 0
                          ? type_header->derivation_index + index
                          : index - 1;
    return type_header->derivation_table[table_index].polymorphic_payload;
}
