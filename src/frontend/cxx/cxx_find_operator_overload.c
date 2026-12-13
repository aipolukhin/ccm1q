/* Finds a viable member or nonmember operator and builds its call with the original argument list and implicit object. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "symbol_kinds.h"
extern void __cdecl cxx_spell_operator_name(int operator_token, const SdsTypeHeader *conversion_type);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *left_type);
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *lookup_class, char lookup_mode);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl cxx_rank_operator_argument(const SdsSymbol *, SdsTypeHeader *, SdsExpression *, int formal_index);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int __cdecl ccm_find_internal_symbol(char);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int unget_token();
extern SdsExpression *__cdecl parse_expression(int);
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int __cdecl expect_token(int);
extern int next_token();
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl cxx_resolve_member_call(SdsSymbol **selected_symbol, SdsTypeHeader *callee_type, SdsExpression *argument_tree, SdsExpression *object_expression, SdsSymbol *implicit_base_record, unsigned int call_flags);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree);
extern char cxx_selected_operator_left_rank;
extern char ccm1q_ref_selected_call_ranks_storage;
extern char cxx_selected_operator_right_rank;
extern char final_operator_right_rank;
extern SdsSymbol *diagnostic_function_symbol;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
extern void __cdecl cxx_after_call(SdsExpression **result_slot);
int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeader *left_type, SdsExpression **left_slot, unsigned char *left_reference, SdsTypeHeader *right_type, SdsExpression *right_operand, int restrict_user_conversions);

int __cdecl cxx_find_operator_overload(
                int operator_token,
                SdsTypeHeader *left_type,
                SdsExpression **left_slot,
                unsigned char *left_reference,
                SdsTypeHeader *right_type,
                SdsExpression *right_operand,
                int restrict_user_conversions)
{
    SdsExpression *parsed_right_operand;
    SdsExpression *left_value;
    SdsExpression *full_arguments;
    int operand_count;
    int marked_count;
    int left_rank;
    SdsTypeHeader *path_out;
    int access_out;
    int member_in_class;
    SdsExpression *argument_tree;
    SdsTypeHeader callee_type;
    int formal_count;
    SdsExpression *callee_node;
    SdsSymbol *lookup_class;
    SdsSymbol *selected_operator;

    if ( right_type )
        operand_count = 2;
    else
        operand_count = 1;
    cxx_spell_operator_name(operator_token, 0);
    selected_operator = 0;
    if ( is_struct_or_union_type(left_type) )
    {
        lookup_class = (SdsSymbol *)struct_descriptor(left_type);
        if ( operator_token == 11 )
        {
            selected_operator = cxx_find_nested_tag(lookup_class, 0);
            path_out = 0;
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
                marked_count = cxx_count_function_parameters(&marked_count, &selected_operator->type_header, 8u);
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
        for ( selected_operator = (SdsSymbol *)ccm_find_internal_symbol(0); selected_operator; selected_operator = cxx_next_same_name_in_scope(selected_operator, 0) )
        {
            marked_count = cxx_count_function_parameters(&marked_count, &selected_operator->type_header, 8u);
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
            if ( next_token() != TOKEN_RIGHT_PAREN )
            {
                unget_token();
                parsed_right_operand = parse_expression(2);
                right_operand = decay_operand(parsed_right_operand);
                expect_token(TOKEN_RIGHT_PAREN);
            }
        }
        else
        {
            right_operand = make_int_constant(0);
        }
    }
    /* Nonstatic member overloads pass the left operand as the implicit object. */
    if ( selected_operator->record_class == SDS_SYMBOL_MEMBER )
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
        cxx_check_member_access(selected_operator, 0, 0, path_out, access_out, &argument_tree->type_header, 0);
        copy_words8(&callee_type, &selected_operator->type_header.kind_qualifiers);
        callee_node = make_symbol_value((SdsDerivationEntry *)selected_operator, &callee_type, 0);
        if ( right_operand )
            right_operand = decay_operand(right_operand);
        argument_tree = cxx_resolve_member_call(
                                            &selected_operator,
                                            &callee_node->type_header,
                                            right_operand,
                                            argument_tree,
                                            (SdsSymbol *)path_out,
                                            2u);
        if ( member_in_class > 0 && selected_operator->record_class == SDS_SYMBOL_MEMBER )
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
        copy_words8(&callee_type, &selected_operator->type_header.kind_qualifiers);
        callee_node = make_symbol_value((SdsDerivationEntry *)selected_operator, &callee_type, 0);
        full_arguments = cxx_prepend_call_argument((unsigned int)argument_tree, (unsigned int)right_operand);
        argument_tree = cxx_resolve_member_call(&selected_operator, &callee_node->type_header, full_arguments, 0, 0, 0);
    }
    cxx_selected_operator_left_rank = ccm1q_ref_selected_call_ranks_storage;
    cxx_selected_operator_right_rank = final_operator_right_rank;
    diagnostic_function_symbol = selected_operator;
    *left_slot = bcall(argument_tree, callee_node);
    cxx_after_call(left_slot);
    return 1;
}
