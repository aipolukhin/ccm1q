/* 0042c536 convert_struct_value (READ: a value converted to a struct type: a value not of a struct or union type through convert_by_constructor; one of the same struct the value made a copy (0043be14, cxx_copy_construct, 0043beda), 1; another struct through cxx_convert_class_value, then convert_by_constructor, the "%sconstructor/conversion ambiguity" error when both apply; 0 when neither (the caller then reports "invalid struct"). Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **a2, int a3, _DWORD *a4) __asm__("FUN_00427089");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_0043be14");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00426e99");
extern SdsNodeCandidate *__cdecl cxx_complete_temporary_initialization(SdsNominalRecordCandidate *, SdsNodeCandidate *) __asm__("FUN_0043beda");
extern int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **a3) __asm__("FUN_00414e8b");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern _DWORD __cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_constructor_conversion_ambigui[] __asm__("s_%sconstructor/conversion_ambigui_004a57ac");
int __cdecl convert_struct_value(SdsTypeHeaderCandidate *type_header, const SdsTypeHeaderCandidate **value_slot, int context) __asm__("FUN_0042c536");

int __cdecl convert_struct_value(SdsTypeHeaderCandidate *type_header, const SdsTypeHeaderCandidate **value_slot, int context)
{
  SdsTypeDescriptorCandidate *target_descriptor; // ebx
  SdsNodeCandidate *variable_node; // eax
  SdsTypeDescriptorCandidate *class_descriptor_seen; // eax
  int context_text; // eax
  SdsTypeHeaderCandidate *value_header; // [esp-4h] [ebp-28h]
  int class_name; // [esp-4h] [ebp-28h]
  int by_constructor; // [esp+Ch] [ebp-18h]
  _DWORD *saved_value; // [esp+10h] [ebp-14h] BYREF
  SdsTypeHeaderCandidate value_type; // [esp+14h] [ebp-10h] BYREF
  int ambiguous; // [esp+1Ch] [ebp-8h] BYREF
  int temporary_symbol; // [esp+20h] [ebp-4h]

  if ( !is_struct_or_union_type(*value_slot) )
    return convert_by_constructor(type_header, (_DWORD **)value_slot, 1, nullptr);
  copy_words8(&value_type, *value_slot);
  target_descriptor = struct_descriptor(type_header);
  if ( target_descriptor == struct_descriptor(&value_type) )
  {
    temporary_symbol = (int)cxx_make_object_temporary(type_header);
    value_header = (SdsTypeHeaderCandidate *)*value_slot;
    variable_node = make_variable_node(temporary_symbol);
    *value_slot = (const SdsTypeHeaderCandidate *)cxx_copy_construct((SdsNodeCandidate *)variable_node, (SdsNodeCandidate *)value_header);
    *value_slot = (const SdsTypeHeaderCandidate *)cxx_complete_temporary_initialization((SdsNominalRecordCandidate *)temporary_symbol, (SdsNodeCandidate *)*value_slot);
    return 1;
  }
  by_constructor = 1;
  saved_value = *value_slot;
  if ( cxx_convert_class_value(&value_type, type_header, (SdsNodeCandidate **)value_slot) )
  {
    by_constructor = 0;
    value_slot = (const SdsTypeHeaderCandidate **)&saved_value;
  }
  ambiguous = 0;
  if ( convert_by_constructor(type_header, (_DWORD **)value_slot, by_constructor, context == 0 ? &ambiguous : nullptr) )
  {
    if ( !by_constructor && !ambiguous )
    {
      class_descriptor_seen = struct_descriptor(type_header);
      class_name = (int)cxx_class_name_text((SdsNominalRecordCandidate *)class_descriptor_seen);
      context_text = diagnostic_context_text(context);
      report_error_with_two_texts(str_constructor_conversion_ambigui, context_text, class_name);
    }
  }
  else if ( by_constructor )
  {
    return 0;
  }
  return 1;
}
