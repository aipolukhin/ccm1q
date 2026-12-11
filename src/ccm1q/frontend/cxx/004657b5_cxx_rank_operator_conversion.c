/* 004657b5 cxx_rank_operator_conversion (READ: IDA. Callback for 004641bc that accepts or rejects a conversion member based on its return type and the current operator conversion mask.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *return_type) __asm__("FUN_00486a80");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int cxx_operator_conversion_mask __asm__("DAT_004b8798");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl header_is_arithmetic(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485b6f");
int __cdecl cxx_rank_operator_conversion(SdsNominalRecordCandidate *conversion_member) __asm__("FUN_004657b5");

int __cdecl cxx_rank_operator_conversion(SdsNominalRecordCandidate *conversion_member)
{
    int returns_reference;
    SdsTypeHeaderCandidate return_type;

    ccm_header_base_step(&conversion_member->type_header_18, &return_type);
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
