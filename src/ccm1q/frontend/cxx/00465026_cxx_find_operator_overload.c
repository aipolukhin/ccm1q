/* 00465026 cxx_find_operator_overload (READ: IDA. Finds a viable member or nonmember operator and builds its call with the original argument list and implicit object.) */
#include "ccm1q_raw.h"
extern void __cdecl cxx_spell_operator_name(int operator_token, const SdsTypeHeaderCandidate *conversion_type) __asm__("FUN_00465aac");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *left_type) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *lookup_class, char lookup_mode) __asm__("FUN_004308cc");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern int __cdecl cxx_rank_operator_argument(const SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, SdsNodeCandidate *, int formal_index) __asm__("FUN_004659ad");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int unget_token() __asm__("FUN_0041a869");
extern SdsNodeCandidate *__cdecl parse_expression(int) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int next_token() __asm__("FUN_0041a750");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call(SdsNominalRecordCandidate **selected_symbol, SdsTypeHeaderCandidate *callee_type, SdsNodeCandidate *argument_tree, SdsNodeCandidate *object_expression, SdsNominalRecordCandidate *implicit_base_record, unsigned int call_flags) __asm__("FUN_00415752");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree) __asm__("FUN_00414a34");
extern char cxx_selected_operator_left_rank __asm__("DAT_004b879c");
extern char ccm1q_ref_004be710 __asm__("DAT_004be710");
extern char cxx_selected_operator_right_rank __asm__("DAT_004b879d");
extern char ccm1q_ref_004be711 __asm__("DAT_004be711");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
extern void __cdecl cxx_after_call(SdsNodeCandidate **result_slot) __asm__("FUN_00416470");
int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left_slot, _BYTE *left_reference, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate *right_operand, int restrict_user_conversions) __asm__("FUN_00465026");

int __cdecl cxx_find_operator_overload(
                int operator_token,
                SdsTypeHeaderCandidate *left_type,
                SdsNodeCandidate **left_slot,
                _BYTE *left_reference,
                SdsTypeHeaderCandidate *right_type,
                SdsNodeCandidate *right_operand,
                int restrict_user_conversions)
{
    SdsNodeCandidate *parsed_right_operand;
    SdsNodeCandidate *left_value;
    SdsNodeCandidate *full_arguments;
    int operand_count;
    int marked_count;
    int left_rank;
    SdsTypeHeaderCandidate *path_out;
    int access_out;
    int member_in_class;
    SdsNodeCandidate *argument_tree;
    SdsTypeHeaderCandidate callee_type;
    int formal_count;
    SdsNodeCandidate *callee_node;
    SdsNominalRecordCandidate *lookup_class;
    SdsNominalRecordCandidate *selected_operator;

    if ( right_type )
        operand_count = 2;
    else
        operand_count = 1;
    cxx_spell_operator_name(operator_token, nullptr);
    selected_operator = nullptr;
    if ( is_struct_or_union_type(left_type) )
    {
        lookup_class = (SdsNominalRecordCandidate *)struct_descriptor(left_type);
        if ( operator_token == 11 )
        {
            selected_operator = cxx_find_nested_tag(lookup_class, 0);
            path_out = nullptr;
            member_in_class = 0;
            access_out = 0;
        }
        else
        {
            member_in_class = cxx_find_member_in_class(lookup_class, &selected_operator, &path_out, &access_out, 0);
        }
        for ( ; selected_operator; selected_operator = cxx_next_same_name_in_scope(selected_operator, 0) )
        {
            if ( operator_token == 13 )
                marked_count = operand_count - 1;
            else
                marked_count = cxx_count_function_parameters(&marked_count, &selected_operator->type_header_18, 8u);
            if ( marked_count < 0 )
                formal_count = -(marked_count + 1);
            else
                formal_count = marked_count;
            if ( operand_count - 1 == formal_count
                && (!right_type || operator_token == 13 || cxx_rank_operator_argument(selected_operator, right_type, right_operand, 0)) )
            {
                break;
            }
        }
    }
    /* The original looks for nonmembers only for tokens that allow them. */
    if ( !selected_operator && operator_token != 11 && operator_token != 13 && operator_token != 15 && operator_token != 31 )
    {
        for ( selected_operator = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0); selected_operator; selected_operator = cxx_next_same_name_in_scope(selected_operator, 0) )
        {
            marked_count = cxx_count_function_parameters(&marked_count, &selected_operator->type_header_18, 8u);
            if ( marked_count < 0 )
                formal_count = -(marked_count + 1);
            else
                formal_count = marked_count;
            if ( formal_count == operand_count )
            {
                if ( *left_reference )
                {
                    *left_slot = make_indirection(*left_slot);
                    *left_reference = 0;
                }
                left_rank = cxx_rank_operator_argument(selected_operator, left_type, *left_slot, 0);
                marked_count = 0;
                if ( left_rank )
                {
                    if ( (!right_type || (marked_count = cxx_rank_operator_argument(selected_operator, right_type, right_operand, 1)) != 0)
                        && (!restrict_user_conversions || left_rank < 5 || marked_count < 5) )
                    {
                        break;
                    }
                }
            }
        }
    }
    if ( !selected_operator )
        return 0;
    if ( right_type && !right_operand )
    {
        if ( operator_token == 13 )
        {
            if ( next_token() != 14 )
            {
                unget_token();
                parsed_right_operand = parse_expression(2);
                right_operand = decay_operand(parsed_right_operand);
                expect_token(14);
            }
        }
        else
        {
            right_operand = make_int_constant(0);
        }
    }
    /* Nonstatic member overloads pass the left operand as the implicit object. */
    if ( selected_operator->record_class_14 == 98 )
    {
        if ( *left_reference )
        {
            left_value = make_indirection(*left_slot);
            argument_tree = make_address_of_function((int)left_value);
            *left_reference = 0;
        }
        else
        {
            argument_tree = cxx_member_address(*left_slot);
        }
        cxx_check_member_access(selected_operator, 0, nullptr, path_out, access_out, &argument_tree->type_header, 0);
        copy_words8(&callee_type, &selected_operator->type_header_18.kind_qualifiers);
        callee_node = make_symbol_value((SdsDerivationEntryCandidate *)selected_operator, &callee_type, 0);
        if ( right_operand )
            right_operand = decay_operand(right_operand);
        argument_tree = cxx_resolve_member_call(
                                            &selected_operator,
                                            &callee_node->type_header,
                                            right_operand,
                                            argument_tree,
                                            (SdsNominalRecordCandidate *)path_out,
                                            2u);
        if ( member_in_class > 0 && selected_operator->record_class_14 == 98 )
            cxx_report_ambiguous_lookup((int)lookup_class, (int)path_out, 0);
    }
    else
    {
        if ( *left_reference )
        {
            *left_reference = 0;
            argument_tree = make_indirection(*left_slot);
        }
        else
        {
            argument_tree = *left_slot;
        }
        argument_tree = decay_operand(argument_tree);
        if ( right_operand )
            right_operand = decay_operand(right_operand);
        copy_words8(&callee_type, &selected_operator->type_header_18.kind_qualifiers);
        callee_node = make_symbol_value((SdsDerivationEntryCandidate *)selected_operator, &callee_type, 0);
        full_arguments = cxx_prepend_call_argument((unsigned int)argument_tree, (unsigned int)right_operand);
        argument_tree = cxx_resolve_member_call(&selected_operator, &callee_node->type_header, full_arguments, nullptr, nullptr, 0);
    }
    cxx_selected_operator_left_rank = ccm1q_ref_004be710;
    cxx_selected_operator_right_rank = ccm1q_ref_004be711;
    diagnostic_function_symbol = selected_operator;
    *left_slot = bcall(argument_tree, callee_node);
    cxx_after_call(left_slot);
    return 1;
}
