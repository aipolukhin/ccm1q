/* 00427089 convert_by_constructor (READ: a value converted to a class by a converting constructor: the class descriptor (struct_descriptor), its first constructor (first_constructor_record; none: 0), the constructors whose parameter count fits (00430302 / 004303ee) checked against the value (00414f4b), a converting copy through a temporary (0043be14, 00426824, 0043beda) when make_node; the value 5; 0 when no constructor. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d735");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, SdsNodeCandidate *) __asm__("FUN_00414f4b");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **a3) __asm__("FUN_00414e8b");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *record, unsigned int flags) __asm__("FUN_004305d4");
extern SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_0043be14");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, unsigned int, int) __asm__("FUN_00426824");
extern SdsNodeCandidate *__cdecl cxx_complete_temporary_initialization(SdsNominalRecordCandidate *, SdsNodeCandidate *) __asm__("FUN_0043beda");
int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **value_slot, int build_copy, _DWORD *ambiguous_out) __asm__("FUN_00427089");

int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **value_slot, int build_copy, _DWORD *ambiguous_out)
{
  SdsTypeDescriptorCandidate *class_descriptor_seen; // eax
  SdsNodeCandidate *variable_node; // eax
  int temporary_symbol; // [esp-Ch] [ebp-58h]
  int match_position; // [esp+1Ch] [ebp-30h]
  SdsTypeHeaderCandidate source_type; // [esp+20h] [ebp-2Ch] BYREF
  int marked_count; // [esp+28h] [ebp-24h] BYREF
  SdsNominalRecordCandidate *converting_constructor; // [esp+2Ch] [ebp-20h]
  int saved_name; // [esp+30h] [ebp-1Ch]
  SdsTypeHeaderCandidate source; // [esp+34h] [ebp-18h] BYREF
  int argument_slack; // [esp+3Ch] [ebp-10h]
  SdsNominalRecordCandidate *descriptor; // [esp+40h] [ebp-Ch]
  SdsNominalRecordCandidate *record; // [esp+44h] [ebp-8h]
  int wanted_count; // [esp+48h] [ebp-4h]

  if ( ambiguous_out )
    *ambiguous_out = 0;
  descriptor = (SdsNominalRecordCandidate *)struct_descriptor(type_header);
  record = first_constructor_record(descriptor);
  if ( !record )
    return 0;
  copy_words8(&source_type, *value_slot);
  wanted_count = 1;
  converting_constructor = cxx_find_virtual_base_list(descriptor);
  if ( converting_constructor )
    wanted_count = 2;
  saved_name = identifier_text;
  identifier_text = 0;
  while ( 1 )
  {
    match_position = cxx_count_function_parameters(&marked_count, &record->type_header_18, 8u);
    argument_slack = match_position < 0 ? -(match_position + 1) - marked_count : match_position - marked_count;
    if ( argument_slack == wanted_count || argument_slack < wanted_count && marked_count + argument_slack >= wanted_count )
    {
      converting_constructor = cxx_find_formal_parameter(0, &record->type_header_18, 8u);
      if ( !converting_constructor || cxx_standard_conversion_rank(&source_type, &converting_constructor->type_header_18, (SdsNodeCandidate *)*value_slot) )
        goto LABEL_26;
      if ( ambiguous_out && is_struct_or_union_type(&source_type) )
      {
        copy_words8(&source, &converting_constructor->type_header_18.kind_qualifiers);
        if ( derivation_has_kind8(&source) )
          ccm_header_base_step(&source, &source);
        if ( !is_struct_or_union_type(&source) || (class_descriptor_seen = struct_descriptor(&source), class_descriptor_seen != (SdsTypeDescriptorCandidate *)descriptor) )
        {
          if ( cxx_convert_class_value(&source_type, &source, nullptr) )
            break;
        }
      }
    }
    record = cxx_next_same_name_in_scope(record, 0);
    if ( !record )
      goto LABEL_26;
  }
  *ambiguous_out = 1;
LABEL_26:
  identifier_text = saved_name;
  if ( !record )
    return 0;
  if ( build_copy )
  {
    record = (SdsNominalRecordCandidate *)cxx_make_object_temporary(type_header);
    temporary_symbol = (int)*value_slot;
    variable_node = make_variable_node((int)record);
    *value_slot = (_DWORD *)cxx_build_constructor_call(descriptor, variable_node, (SdsNodeCandidate *)temporary_symbol, 0, 1);
    *value_slot = (_DWORD *)cxx_complete_temporary_initialization(record, (SdsNodeCandidate *)*value_slot);
  }
  return 5;
}
