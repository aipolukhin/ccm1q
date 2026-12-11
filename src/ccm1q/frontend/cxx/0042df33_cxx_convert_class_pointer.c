/* 0042df33 cxx_convert_class_pointer (READ: IDA. Converts pointers, references and member pointers across class relationships. Emits the original base adjustment, null test and ambiguity diagnostics.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_illegal_member_pointer_conversio[] __asm__("s_illegal_member_pointer_conversio_004a5770");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8, unsigned int, _DWORD *) __asm__("FUN_0040b670");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out) __asm__("FUN_0042f8bb");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern SdsNodeCandidate *__cdecl cxx_convert_member_pointer_base(SdsNodeCandidate *operand, SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int reverse_conversion) __asm__("FUN_0045cabf");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_cannot_resolve_cast_of_overloade[] __asm__("s_cannot_resolve_cast_of_overloade_004a5830");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern void __cdecl cxx_check_member_function_address(SdsNodeCandidate *function_expression, int argument_index, int address_mode) __asm__("FUN_0042e775");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern char str_cannot_convert_virtual_base_to_d[] __asm__("s_cannot_convert_virtual_base_to_d_004a5860");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_cxxcast_base[] __asm__("s_cxxcast:_base_004a5890");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
int __cdecl cxx_convert_class_pointer(SdsNodeCandidate **expression_slot, SdsTypeHeaderCandidate *target_type) __asm__("FUN_0042df33");

int __cdecl cxx_convert_class_pointer(SdsNodeCandidate **expression_slot, SdsTypeHeaderCandidate *target_type)
{
  int source_is_function;
  SdsNodeCandidate *temporary_lvalue;
  SdsNodeCandidate *temporary_assignment;
  SdsNodeCandidate *offset_argument_pair;
  SdsNodeCandidate *virtual_pointer_address;
  SdsNodeCandidate *unchanged_result;
  SdsNodeCandidate *null_result;
  SdsNodeCandidate *original_address;
  SdsNodeCandidate *temporary_value;
  int virtual_pointer_offset;
  int reverse_conversion;
  int target_class;
  int base_path;
  SdsNodeCandidate *object_address;
  int reference_cast;
  int source_class;
  SdsNodeCandidate *tested_address;
  int access_out;
  SdsNodeCandidate *adjusted_address;
  unsigned int nonvirtual_offset;
  SdsTypeHeaderCandidate source_object_type;
  SdsTypeHeaderCandidate offset_type;
  int ambiguous_out;
  SdsTypeHeaderCandidate *source_type;
  SdsNodeCandidate *reusable_address;
  SdsTypeHeaderCandidate target_object_type;
  int fixed_offset;

  ccm_header_base_step(target_type, &target_object_type);
  source_type = &(*expression_slot)->type_header;
  /* Member-pointer representations need their own adjustment rules. */
  if ( derivation_has_kind16(target_type) )
  {
    if ( ((const SdsNodeCandidate *)source_type)->opcode == 8 )
    {
      if ( !ccm_header_is_integer(source_type) || ((SdsNodeCandidate *)source_type)->value_or_left_1c && header_is_function(&target_object_type) )
        ccm_raw_template_message(str_illegal_member_pointer_conversio);
      copy_words8(*expression_slot, target_type);
      return 1;
    }
    else if ( derivation_has_kind16(source_type) && (source_is_function = header_is_function(source_type), source_is_function == header_is_function(target_type)) )
    {
      target_class = (int)struct_descriptor(target_type);
      source_class = (int)struct_descriptor(source_type);
      if ( source_class == target_class || ((const SdsNodeCandidate *)source_type)->opcode == 12 && derivation_has_kind16(source_type) )
      {
        if ( ((const SdsNodeCandidate *)source_type)->opcode == 12 )
          *expression_slot = make_unary_node(0x19u, (unsigned int)*expression_slot, target_type);
        else
          copy_words8(*expression_slot, target_type);
        return 1;
      }
      else
      {
        reverse_conversion = 0;
        base_path = (int)cxx_resolve_accessible_base_path(
                                    source_class,
                                    (SdsNominalRecordCandidate *)target_class,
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
                                      (SdsNominalRecordCandidate *)base_path,
                                      &ambiguous_out,
                                      &access_out);
        }
        if ( !base_path )
          goto invalid_member_pointer_conversion;
        if ( ambiguous_out )
          cxx_report_ambiguous_lookup(target_class, base_path, source_class);
        *expression_slot = cxx_convert_member_pointer_base(
                                          *expression_slot,
                                          (SdsNominalRecordCandidate *)target_class,
                                          (SdsNominalRecordCandidate *)base_path,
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
      if ( (((const SdsNodeCandidate *)source_type)->opcode == 12 || ((const SdsNodeCandidate *)source_type)->opcode == 13)
        && derivation_kind_at(source_type, 1) == 2 )
      {
        if ( !types_assignable(source_type, target_type, 1)
          && cxx_next_same_name_in_scope((SdsNominalRecordCandidate *)((SdsNodeCandidate *)source_type)->value_or_left_1c, 0) )
        {
          report_error_with_text(str_cannot_resolve_cast_of_overloade, (int)&((SdsNominalRecordCandidate *)((SdsNodeCandidate *)source_type)->value_or_left_1c)->name_prefix_30[0]);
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
                                (SdsNominalRecordCandidate *)source_class,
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
                                  (SdsNominalRecordCandidate *)source_class,
                                  &ambiguous_out,
                                  &access_out);
    }
    if ( base_path )
    {
      if ( ambiguous_out )
        cxx_report_ambiguous_lookup(source_class, base_path, target_class);
      if ( reverse_conversion && (*(_BYTE *)(base_path + 11) & 2) != 0 )
        ccm_raw_template_message(str_cannot_convert_virtual_base_to_d);
      nonvirtual_offset = cxx_base_offset(
              (SdsNominalRecordCandidate *)source_class,
              (SdsNominalRecordCandidate *)base_path,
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
          temporary_assignment = make_assignment(51, temporary_lvalue, original_address);
          tested_address = ccm1q_construct_49_50(49, temporary_assignment, temporary_value);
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
            offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(adjusted_address, -nonvirtual_offset, &target_object_type);
          else
            offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(adjusted_address, nonvirtual_offset, &target_object_type);
          adjusted_address = offset_argument_pair;
        }
        else
        {
          virtual_pointer_address = (SdsNodeCandidate *)cxx_make_offset_argument_pair(adjusted_address, virtual_pointer_offset, &offset_type);
          adjusted_address = make_indirection(virtual_pointer_address);
          adjusted_address = (SdsNodeCandidate *)cxx_make_offset_argument_pair(adjusted_address, fixed_offset, &target_object_type);
        }
        if ( object_address == reusable_address
          && (object_address->opcode == 9 || object_address->opcode == 12) )
        {
          object_address = adjusted_address;
        }
        else
        {
          unchanged_result = copy_expression_tree(reusable_address);
          null_result = (SdsNodeCandidate *)cxx_make_offset_argument_pair(unchanged_result, 0, &target_object_type);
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
