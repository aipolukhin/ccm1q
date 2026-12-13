/* Resolves unary and postfix operators on class operands with the original conversion mask and postfix int argument. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *operand_type);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int cxx_operator_conversion_mask;
extern int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeader *left_type, SdsExpression **left_slot, unsigned char *left_reference, SdsTypeHeader *right_type, SdsExpression *right_operand, int restrict_user_conversions);
extern SdsTypeHeader int_type_header;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl convert_by_conversion_operator(int, int, SdsExpression **, unsigned char *);
extern int __cdecl cxx_rank_operator_conversion(SdsSymbol *conversion_member);
int __cdecl cxx_resolve_unary_operator(int operator_token, SdsExpression **operand_slot, unsigned char *operand_reference, int postfix);

int __cdecl cxx_resolve_unary_operator(int operator_token, SdsExpression **operand_slot, unsigned char *operand_reference, int postfix)
{
    int overload_found;
    SdsTypeDescriptor *class_descriptor;
    SdsTypeHeader operand_type;

    if ( *operand_reference )
        ccm_header_base_step(&(*operand_slot)->type_header, &operand_type);
    else
        copy_words8(&operand_type.kind_qualifiers, &(*operand_slot)->type_header.kind_qualifiers);
    if ( !is_struct_or_union_type(&operand_type) )
        return 0;
    switch ( operator_token )
    {
        case TOKEN_PLUS:
        case TOKEN_EXCLAMATION:
            cxx_operator_conversion_mask = 6;
            break;
        case TOKEN_MINUS:
            cxx_operator_conversion_mask = 2;
            break;
        case TOKEN_AMPERSAND:
        case TOKEN_INCREMENT:
        case TOKEN_DECREMENT:
            cxx_operator_conversion_mask = 22;
            break;
        case TOKEN_STAR:
            cxx_operator_conversion_mask = 4;
            break;
        case TOKEN_ARROW:
            cxx_operator_conversion_mask = 8;
            break;
        case TOKEN_TILDE:
            cxx_operator_conversion_mask = 1;
            break;
        default:
            break;
    }
    /* Postfix overloads receive a synthesized int operand. */
    if ( postfix )
        overload_found = cxx_find_operator_overload(operator_token, &operand_type, operand_slot, operand_reference, &int_type_header, 0, 0);
    else
        overload_found = cxx_find_operator_overload(operator_token, &operand_type, operand_slot, operand_reference, 0, 0, 0);
    if ( overload_found )
        return 1;
    if ( postfix && cxx_find_operator_overload(operator_token, &operand_type, operand_slot, operand_reference, 0, 0, 0) )
        return 1;
    if ( operator_token != TOKEN_AMPERSAND )
    {
        class_descriptor = struct_descriptor(&operand_type);
        convert_by_conversion_operator((int)class_descriptor, (int)cxx_rank_operator_conversion, operand_slot, operand_reference);
    }
    return 0;
}
