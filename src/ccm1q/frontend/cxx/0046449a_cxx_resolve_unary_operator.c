/* 0046449a cxx_resolve_unary_operator (READ: IDA. Resolves unary and postfix operators on class operands with the original conversion mask and postfix int argument.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *operand_type) __asm__("FUN_00486a80");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int cxx_operator_conversion_mask __asm__("DAT_004b8798");
extern int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left_slot, _BYTE *left_reference, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate *right_operand, int restrict_user_conversions) __asm__("FUN_00465026");
extern SdsTypeHeaderCandidate int_type_header __asm__("DAT_004b4b68");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl convert_by_conversion_operator(int, int, SdsNodeCandidate **, _BYTE *) __asm__("FUN_004641bc");
extern int __cdecl cxx_rank_operator_conversion(SdsNominalRecordCandidate *conversion_member) __asm__("FUN_004657b5");
int __cdecl cxx_resolve_unary_operator(int operator_token, SdsNodeCandidate **operand_slot, _BYTE *operand_reference, int postfix) __asm__("FUN_0046449a");

int __cdecl cxx_resolve_unary_operator(int operator_token, SdsNodeCandidate **operand_slot, _BYTE *operand_reference, int postfix)
{
    int overload_found;
    SdsTypeDescriptorCandidate *class_descriptor;
    SdsTypeHeaderCandidate operand_type;

    if ( *operand_reference )
        ccm_header_base_step(&(*operand_slot)->type_header, &operand_type);
    else
        copy_words8(&operand_type.kind_qualifiers, &(*operand_slot)->type_header.kind_qualifiers);
    if ( !is_struct_or_union_type(&operand_type) )
        return 0;
    switch ( operator_token )
    {
        case 3:
        case 12:
            cxx_operator_conversion_mask = 6;
            break;
        case 4:
            cxx_operator_conversion_mask = 2;
            break;
        case 5:
        case 35:
        case 36:
            cxx_operator_conversion_mask = 22;
            break;
        case 7:
            cxx_operator_conversion_mask = 4;
            break;
        case 31:
            cxx_operator_conversion_mask = 8;
            break;
        case 41:
            cxx_operator_conversion_mask = 1;
            break;
        default:
            break;
    }
    /* Postfix overloads receive a synthesized int operand. */
    if ( postfix )
        overload_found = cxx_find_operator_overload(operator_token, &operand_type, operand_slot, operand_reference, &int_type_header, nullptr, 0);
    else
        overload_found = cxx_find_operator_overload(operator_token, &operand_type, operand_slot, operand_reference, 0, nullptr, 0);
    if ( overload_found )
        return 1;
    if ( postfix && cxx_find_operator_overload(operator_token, &operand_type, operand_slot, operand_reference, 0, nullptr, 0) )
        return 1;
    if ( operator_token != 5 )
    {
        class_descriptor = struct_descriptor(&operand_type);
        convert_by_conversion_operator((int)class_descriptor, (int)cxx_rank_operator_conversion, operand_slot, operand_reference);
    }
    return 0;
}
