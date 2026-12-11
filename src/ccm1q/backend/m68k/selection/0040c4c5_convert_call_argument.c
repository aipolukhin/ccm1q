/* 0040c4c5 convert_call_argument (READ: an argument list (COMMA 50) converted right to left: each argument to its formal parameter (next_parameter_record, convert_for_assignment with its ordinal; "too many arguments"), promoted (argument_promotion_code), its stack bytes counted (allocate_member_offset mode 3), an ARG node (make_unary_node 0x21)) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern _DWORD __cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_too_many_arguments[] __asm__("s_%stoo_many_arguments_004a1aa0");
extern void __cdecl cxx_check_member_function_address(SdsNodeCandidate *, int, int) __asm__("FUN_0042e775");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int a3) __asm__("FUN_0040bcb5");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl argument_promotion_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487e73");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_argument_cannot_be_void[] __asm__("s_argument_cannot_be_void_004a1be4");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern _DWORD __cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_0042fe77");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsTypeHeaderCandidate signed_char_type_header __asm__("DAT_004b4b48");
extern _DWORD __cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00426e99");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern _DWORD long_type_header[2] __asm__("DAT_004b4b78");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern _UNKNOWN stack_pointer_node __asm__("DAT_004bc720");
extern _DWORD __cdecl make_assignment(int, _DWORD *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern _DWORD __cdecl ccm1q_construct_49_50(int, int, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 a1, unsigned int a2, _DWORD *a3) __asm__("FUN_0040b670");
extern SdsNodeCandidate *__cdecl cxx_member_pointer_argument(SdsNodeCandidate *expression, SdsTypeHeaderCandidate *argument_type) __asm__("FUN_0045d058");
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0041dbe8");
SdsNodeCandidate *__cdecl convert_call_argument(SdsNodeCandidate *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal) __asm__("FUN_0040c4c5");

SdsNodeCandidate *__cdecl convert_call_argument(
        SdsNodeCandidate *argument_tree,
        int *argument_bytes,
        void **formal_cursor,
        int *argument_ordinal)
{
  int too_many_context; // eax
  _WORD *temporary_copy; // eax
  SdsNodeCandidate *stack_pointer_copy; // eax
  SdsNodeCandidate *stack_pointer_bytes; // eax
  SdsNodeCandidate *adjusted_stack_pointer; // eax
  int temporary_assignment; // eax
  unsigned int copy_sequence; // eax
  SdsNodeCandidate *negative_size_constant; // [esp-4h] [ebp-48h]
  SdsTypeHeaderCandidate argument_pointer_type; // [esp+Ch] [ebp-38h] BYREF
  _DWORD *argument_temporary; // [esp+14h] [ebp-30h]
  SdsTypeHeaderCandidate byte_pointer_type; // [esp+18h] [ebp-2Ch] BYREF
  SdsNodeCandidate *stack_adjustment; // [esp+20h] [ebp-24h]
  int argument_size; // [esp+24h] [ebp-20h]
  SdsNodeCandidate *converted_first; // [esp+28h] [ebp-1Ch]
  int bytes_before; // [esp+2Ch] [ebp-18h]
  SdsTypeHeaderCandidate argument_type; // [esp+30h] [ebp-14h] BYREF
  SdsTypeHeaderCandidate *argument_header; // [esp+38h] [ebp-Ch]
  SdsNominalRecordCandidate *formal_record; // [esp+3Ch] [ebp-8h]
  SdsNodeCandidate *converted_rest; // [esp+40h] [ebp-4h]
  SdsNodeCandidate *class_copy; // [esp+4Ch] [ebp+8h]

  argument_header = &argument_tree->type_header;
  if ( argument_tree->opcode == 50 )
  {
    converted_first = convert_call_argument(
            (SdsNodeCandidate *)argument_header[3].derivation_table,
            argument_bytes,
            formal_cursor,
            argument_ordinal);
    converted_rest = convert_call_argument(
            (SdsNodeCandidate *)argument_tree->value_hi_or_right_20,
            argument_bytes,
            formal_cursor,
            argument_ordinal);
    argument_header = &argument_tree->type_header;
    argument_tree->value_or_left_1c = (unsigned int)converted_rest;
    *(_DWORD *)&argument_header[4].kind_qualifiers = converted_first;
    copy_words8(argument_header, converted_rest);
  }
  else
  {
    if ( *formal_cursor )
    {
      formal_record = *next_parameter_record((SdsNominalRecordCandidate **)formal_cursor, (SdsNominalRecordCandidate **)formal_cursor);
      if ( formal_record->record_class_14 == 115 )
      {
        *formal_cursor = nullptr;
        if ( (formal_record->flags_04 & 1) == 0 )
        {
          too_many_context = diagnostic_context_text(-1);
          report_format_0x12(str_too_many_arguments, too_many_context);
        }
        if ( opt_50_dialect )
        {
          argument_header = &argument_tree->type_header;
          if ( (argument_tree->opcode == 12 || LOBYTE(argument_header[1].derivation_index) == 13)
            && (header_is_pointer(argument_header) || derivation_has_kind16(argument_header))
            && derivation_kind_at(argument_header, 1) == 2 )
          {
            cxx_check_member_function_address(argument_tree, *argument_ordinal, -1);
          }
        }
      }
      else
      {
        copy_words8(&argument_type, &formal_record->type_header_18.kind_qualifiers);
        argument_tree = convert_for_assignment(&argument_type, argument_tree, *argument_ordinal);
        if ( !argument_tree )
          argument_tree = (SdsNodeCandidate *)make_int_constant(0);
      }
    }
    argument_header = &argument_tree->type_header;
    argument_type.kind_qualifiers = argument_promotion_code(&argument_tree->type_header);
    if ( argument_type.kind_qualifiers )
    {
      argument_type.derivation_count = 0;
      argument_tree = backend_convert_expression_type(argument_tree, &argument_type);
    }
    else if ( header_is_void(argument_header) )
    {
      ccm_raw_template_message(str_argument_cannot_be_void);
      argument_tree = (SdsNodeCandidate *)make_int_constant(0);
    }
    copy_words8(&argument_type, argument_tree);
    bytes_before = *argument_bytes;
    allocate_member_offset(argument_bytes, &argument_type, 3, nullptr);
    argument_size = *argument_bytes - bytes_before;
    ++*argument_ordinal;
    if ( opt_50_dialect && cxx_passes_class_copy(&argument_type) )
    {
      if ( ccm_qualifier_test(&argument_type, 0xC0u, 3u) )
        clear_qualifiers(&argument_type, 192, 3);
      make_pointer_type(&argument_type, &argument_pointer_type);
      make_pointer_type(&signed_char_type_header, &byte_pointer_type);
      argument_temporary = (_DWORD *)make_temporary(&argument_pointer_type);
      temporary_copy = copy_expression_tree(argument_temporary);
      class_copy = (SdsNodeCandidate *)cxx_copy_construct((SdsNodeCandidate *)temporary_copy, (SdsNodeCandidate *)&argument_tree->type_header);
      negative_size_constant = (SdsNodeCandidate *)make_typed_constant(-argument_size, long_type_header);
      stack_pointer_copy = backend_copy_expression_node(&stack_pointer_node);
      stack_pointer_bytes = backend_convert_expression_type(stack_pointer_copy, &byte_pointer_type);
      stack_adjustment = (SdsNodeCandidate *)make_assignment(52, stack_pointer_bytes, negative_size_constant);
      adjusted_stack_pointer = backend_convert_expression_type(stack_adjustment, &argument_pointer_type);
      temporary_assignment = make_assignment(51, argument_temporary, adjusted_stack_pointer);
      copy_sequence = ccm1q_construct_49_50(49, temporary_assignment, class_copy);
      argument_tree = make_unary_node(0x21u, copy_sequence, &argument_type);
      argument_tree->flags_candidate |= 0x40u;
    }
    else
    {
      if ( derivation_has_kind16(&argument_type) )
        argument_tree = (SdsNodeCandidate *)cxx_member_pointer_argument(argument_tree, &argument_type);
      return make_unary_node(0x21u, (unsigned int)argument_tree, &argument_type);
    }
  }
  return argument_tree;
}
