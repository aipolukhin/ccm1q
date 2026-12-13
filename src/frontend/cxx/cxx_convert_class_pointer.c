/* Converts pointers, references and member pointers across class relationships. Emits the original base adjustment, null test and ambiguity diagnostics. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_illegal_member_pointer_conversio[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern SdsExpression *__cdecl cxx_convert_member_pointer_base(SdsExpression *operand, SdsSymbol *derived_class, SdsSymbol *base_record, int reverse_conversion);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_cannot_resolve_cast_of_overloade[];
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern void __cdecl cxx_check_member_function_address(SdsExpression *function_expression, int argument_index, int address_mode);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern char str_cannot_convert_virtual_base_to_d[];
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern int __cdecl ccm_template_error(char *Source);
extern char str_cxxcast_base[];
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl has_side_effects(int);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
int __cdecl cxx_convert_class_pointer(SdsExpression **expression_slot, SdsTypeHeader *target_type);

int __cdecl cxx_convert_class_pointer(SdsExpression **expression_slot, SdsTypeHeader *target_type)
{
  int source_is_function;
  SdsExpression *temporary_lvalue;
  SdsExpression *temporary_assignment;
  SdsExpression *offset_argument_pair;
  SdsExpression *virtual_pointer_address;
  SdsExpression *unchanged_result;
  SdsExpression *null_result;
  SdsExpression *original_address;
  SdsExpression *temporary_value;
  int virtual_pointer_offset;
  int reverse_conversion;
  int target_class;
  int base_path;
  SdsExpression *object_address;
  int reference_cast;
  int source_class;
  SdsExpression *tested_address;
  int access_out;
  SdsExpression *adjusted_address;
  unsigned int nonvirtual_offset;
  SdsTypeHeader source_object_type;
  SdsTypeHeader offset_type;
  int ambiguous_out;
  SdsTypeHeader *source_type;
  SdsExpression *reusable_address;
  SdsTypeHeader target_object_type;
  int fixed_offset;

  ccm_header_base_step(target_type, &target_object_type);
  source_type = &(*expression_slot)->type_header;
  /* Member-pointer representations need their own adjustment rules. */
  if ( derivation_has_kind16(target_type) )
  {
    if ( ((const SdsExpression *)source_type)->opcode == EXPR_CONSTANT )
    {
      if ( !ccm_header_is_integer(source_type) || ((SdsExpression *)source_type)->value_or_left && header_is_function(&target_object_type) )
        ccm_raw_template_message(str_illegal_member_pointer_conversio);
      copy_words8(*expression_slot, target_type);
      return 1;
    }
    else if ( derivation_has_kind16(source_type) && (source_is_function = header_is_function(source_type), source_is_function == header_is_function(target_type)) )
    {
      target_class = (int)struct_descriptor(target_type);
      source_class = (int)struct_descriptor(source_type);
      if ( source_class == target_class || ((const SdsExpression *)source_type)->opcode == EXPR_SYMBOL && derivation_has_kind16(source_type) )
      {
        if ( ((const SdsExpression *)source_type)->opcode == EXPR_SYMBOL )
          *expression_slot = make_unary_node(EXPR_CONVERT, (unsigned int)*expression_slot, target_type);
        else
          copy_words8(*expression_slot, target_type);
        return 1;
      }
      else
      {
        reverse_conversion = 0;
        base_path = (int)cxx_resolve_accessible_base_path(
                                    source_class,
                                    (SdsSymbol *)target_class,
                                    &ambiguous_out,
                                    &access_out);
        if ( !base_path )
        {
          reverse_conversion = 1;
          base_path = source_class;
          source_class = target_class;
          target_class = base_path;
          base_path = (int)cxx_resolve_accessible_base_path(
                                      source_class,
                                      (SdsSymbol *)base_path,
                                      &ambiguous_out,
                                      &access_out);
        }
        if ( !base_path )
          goto invalid_member_pointer_conversion;
        if ( ambiguous_out )
          cxx_report_ambiguous_lookup(target_class, base_path, source_class);
        *expression_slot = cxx_convert_member_pointer_base(
                                          *expression_slot,
                                          (SdsSymbol *)target_class,
                                          (SdsSymbol *)base_path,
                                          reverse_conversion);
        if ( *expression_slot )
        {
          copy_words8(*expression_slot, target_type);
          return 1;
        }
        else
        {
invalid_member_pointer_conversion:
          ccm_raw_template_message(str_illegal_member_pointer_conversio);
          *expression_slot = make_typed_constant(0, target_type);
          return 1;
        }
      }
    }
    else
    {
      ccm_raw_template_message(str_illegal_member_pointer_conversio);
      *expression_slot = make_typed_constant(0, target_type);
      return 1;
    }
  }
  else
  {
    if ( derivation_has_kind8(target_type) )
    {
      copy_words8(&source_object_type, source_type);
      object_address = cxx_member_address(*expression_slot);
      make_pointer_type(&target_object_type, &offset_type);
      reference_cast = 1;
    }
    else
    {
      if ( (((const SdsExpression *)source_type)->opcode == EXPR_SYMBOL || ((const SdsExpression *)source_type)->opcode == EXPR_PC_RELATIVE_SYMBOL)
        && derivation_kind_at(source_type, 1) == 2 )
      {
        if ( !types_assignable(source_type, target_type, 1)
          && cxx_next_same_name_in_scope((SdsSymbol *)((SdsExpression *)source_type)->value_or_left, 0) )
        {
          report_error_with_text(str_cannot_resolve_cast_of_overloade, (int)&((SdsSymbol *)((SdsExpression *)source_type)->value_or_left)->name[0]);
        }
        cxx_check_member_function_address(*expression_slot, 0, 0);
      }
      ccm_header_base_step(source_type, &source_object_type);
      object_address = *expression_slot;
      copy_words8(&offset_type, target_type);
      reference_cast = 0;
    }
    if ( type_base_code(&target_object_type) != 10 || type_base_code(&source_object_type) != 10 )
      goto no_base_adjustment;
    target_class = (int)struct_descriptor(&target_object_type);
    source_class = (int)struct_descriptor(&source_object_type);
    reverse_conversion = 0;
    base_path = (int)cxx_resolve_accessible_base_path(
                                target_class,
                                (SdsSymbol *)source_class,
                                &ambiguous_out,
                                &access_out);
    if ( !base_path )
    {
      reverse_conversion = 1;
      base_path = source_class;
      source_class = target_class;
      target_class = base_path;
      base_path = (int)cxx_resolve_accessible_base_path(
                                  base_path,
                                  (SdsSymbol *)source_class,
                                  &ambiguous_out,
                                  &access_out);
    }
    if ( base_path )
    {
      if ( ambiguous_out )
        cxx_report_ambiguous_lookup(source_class, base_path, target_class);
      if ( reverse_conversion && (*(unsigned char *)(base_path + 11) & 2) != 0 )
        ccm_raw_template_message(str_cannot_convert_virtual_base_to_d);
      nonvirtual_offset = cxx_base_offset(
              (SdsSymbol *)source_class,
              (SdsSymbol *)base_path,
              &fixed_offset,
              &virtual_pointer_offset);
      if ( nonvirtual_offset == -1 )
        ccm_template_error(str_cxxcast_base);
      if ( fixed_offset != -1 || nonvirtual_offset )
      {
        /* Evaluate a shared pointer operand once before the null test and adjustment. */
        if ( has_side_effects((int)object_address) )
        {
          reusable_address = make_temporary(&object_address->type_header);
          temporary_value = reusable_address;
          original_address = object_address;
          temporary_lvalue = copy_expression_tree(reusable_address);
          temporary_assignment = make_assignment(EXPR_ASSIGN, temporary_lvalue, original_address);
          tested_address = make_comma_expression(EXPR_COMMA, temporary_assignment, temporary_value);
        }
        else
        {
          reusable_address = object_address;
          tested_address = copy_expression_tree(object_address);
        }
        adjusted_address = copy_expression_tree(reusable_address);
        if ( fixed_offset == -1 )
        {
          if ( reverse_conversion )
            offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(adjusted_address, -nonvirtual_offset, &target_object_type);
          else
            offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(adjusted_address, nonvirtual_offset, &target_object_type);
          adjusted_address = offset_argument_pair;
        }
        else
        {
          virtual_pointer_address = (SdsExpression *)cxx_make_offset_argument_pair(adjusted_address, virtual_pointer_offset, &offset_type);
          adjusted_address = make_indirection(virtual_pointer_address);
          adjusted_address = (SdsExpression *)cxx_make_offset_argument_pair(adjusted_address, fixed_offset, &target_object_type);
        }
        if ( object_address == reusable_address
          && (object_address->opcode == EXPR_VARIABLE || object_address->opcode == EXPR_SYMBOL) )
        {
          object_address = adjusted_address;
        }
        else
        {
          unchanged_result = copy_expression_tree(reusable_address);
          null_result = (SdsExpression *)cxx_make_offset_argument_pair(unchanged_result, 0, &target_object_type);
          object_address = make_conditional(tested_address, adjusted_address, null_result);
        }
        if ( reference_cast )
          object_address = make_indirection(object_address);
        *expression_slot = object_address;
        return 1;
      }
      else if ( reference_cast )
      {
        copy_words8(object_address, &offset_type);
        *expression_slot = make_indirection(object_address);
        return 1;
      }
      else
      {
        return 0;
      }
    }
    else
    {
no_base_adjustment:
      if ( reference_cast )
      {
        copy_words8(object_address, &offset_type);
        *expression_slot = make_indirection(object_address);
        return 1;
      }
      else
      {
        return 0;
      }
    }
  }
}
