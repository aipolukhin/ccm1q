/* Read an indexed derivation payload with the original count limit, first-entry marker, and negative direct-table index encoding. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
unsigned int __cdecl derivation_payload_at(SdsTypeHeader *type_header, int index);

unsigned int __cdecl derivation_payload_at(SdsTypeHeader *type_header, int index)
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
