#include "compiler_abi.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *return_type);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int cxx_operator_conversion_mask;
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl header_is_arithmetic(SdsTypeHeader *type_header);
int __cdecl cxx_rank_operator_conversion(SdsSymbol *conversion_member);

int __cdecl cxx_rank_operator_conversion(SdsSymbol *conversion_member)
{
    int returns_reference;
    SdsTypeHeader return_type;

    ccm_header_base_step(&conversion_member->type_header, &return_type);
    returns_reference = derivation_has_kind8(&return_type);
    if ( returns_reference )
        ccm_header_base_step(&return_type, &return_type);
    /* The operator mask can require a reference before testing the referred type. */
    if ( (cxx_operator_conversion_mask & 0x10) != 0 && !returns_reference )
        return -1;
    if ( (cxx_operator_conversion_mask & 1) != 0 )
    {
        if ( ccm_header_is_integer(&return_type) || ((cxx_operator_conversion_mask & 4) != 0 && header_is_pointer(&return_type)) )
            return 0;
        else
            return -1;
    }
    else if ( (cxx_operator_conversion_mask & 8) != 0 )
    {
        if ( header_is_pointer(&return_type) && (ccm_header_base_step(&return_type, &return_type), is_struct_or_union_type(&return_type)) )
            return 0;
        else
            return -1;
    }
    else if ( (cxx_operator_conversion_mask & 0x20) != 0 )
    {
        if ( (header_is_pointer(&return_type) || derivation_has_kind8(&return_type))
            && derivation_kind_at(&return_type, 1) == 2 )
        {
            return 0;
        }
        else
        {
            return -1;
        }
    }
    else if ( (cxx_operator_conversion_mask & 4) != 0 && header_is_pointer(&return_type) )
    {
        return 0;
    }
    else if ( (cxx_operator_conversion_mask & 2) != 0 && header_is_arithmetic(&return_type) )
    {
        return 0;
    }
    else if ( (cxx_operator_conversion_mask & 0x40) != 0 && derivation_has_kind16(&return_type) )
    {
        return 0;
    }
    else
    {
        return -1;
    }
}
