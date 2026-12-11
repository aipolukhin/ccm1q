/* 004641bc convert_by_conversion_operator (READ: a class value converted by its conversion operator: find_conversion_operator (none: 0; two: the ambiguity error); with a node: the operator called on the object (the call built through 00430b7a, 0042bd75, cxx_check_member_access, make_function_call 00415752 and 0040ff38) and 1. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl find_conversion_operator(int, int, int *, _BYTE *, int *) __asm__("FUN_004655a5");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_ambiguous_conversions_from_class[] __asm__("s_ambiguous_conversions_from_class_004a8838");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, SdsTypeHeaderCandidate **, int *, char) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int) __asm__("FUN_0042bd75");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_docnvop[] __asm__("s_docnvop_004a8bb0");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *, int) __asm__("FUN_00401411");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call(SdsNominalRecordCandidate **, SdsTypeHeaderCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_00415752");
extern int diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
extern void __cdecl cxx_after_call(SdsNodeCandidate **) __asm__("FUN_00416470");
int __cdecl convert_by_conversion_operator(int class_record, int rank_callback, SdsNodeCandidate **node_slot, _BYTE *reference_flag) __asm__("FUN_004641bc");

int __cdecl convert_by_conversion_operator(int class_record, int rank_callback, SdsNodeCandidate **node_slot, _BYTE *reference_flag)
{
  int class_name; // eax
  SdsNodeCandidate *object_value; // eax
  int ambiguous; // [esp+10h] [ebp-12Ch] BYREF
  int access_level; // [esp+14h] [ebp-128h] BYREF
  int access_flags; // [esp+18h] [ebp-124h] BYREF
  SdsNodeCandidate *argument_tree; // [esp+1Ch] [ebp-120h]
  int overload_rank; // [esp+20h] [ebp-11Ch]
  _BYTE candidate_text[256]; // [esp+24h] [ebp-118h] BYREF
  SdsNodeCandidate *object_node; // [esp+124h] [ebp-18h]
  SdsTypeHeaderCandidate operator_type; // [esp+128h] [ebp-14h] BYREF
  int operator_ambiguous; // [esp+130h] [ebp-Ch] BYREF
  SdsNodeCandidate *callee_node; // [esp+134h] [ebp-8h]
  SdsDerivationEntryCandidate *operator_record; // [esp+138h] [ebp-4h] BYREF

  ambiguous = 0;
  operator_record = (SdsDerivationEntryCandidate *)find_conversion_operator(class_record, rank_callback, &operator_ambiguous, candidate_text, &ambiguous);
  if ( !operator_record )
    return 0;
  if ( node_slot )
  {
    if ( operator_ambiguous )
    {
      class_name = (int)cxx_class_name_text((SdsNominalRecordCandidate *)class_record);
      report_error_with_text(str_ambiguous_conversions_from_class, class_name);
    }
    lib_strcpy(&identifier_text, (const char *)&operator_record[6]);
    overload_rank = cxx_find_member_in_class((SdsNominalRecordCandidate *)class_record, (SdsNominalRecordCandidate **)&operator_record, (SdsTypeHeaderCandidate **)&access_level, &access_flags, 0);
    if ( !operator_ambiguous && overload_rank > 0 )
      cxx_report_ambiguous_lookup(class_record, access_level, 0);
    if ( !operator_record )
      ccm_template_error(str_docnvop);
    if ( reference_flag && *reference_flag )
    {
      object_value = make_indirection(*node_slot);
      object_node = make_address_of_function((int)object_value);
      *reference_flag = 0;
    }
    else
    {
      object_node = (SdsNodeCandidate *)cxx_member_address((SdsNodeCandidate *)&(*node_slot)->type_header);
    }
    cxx_check_member_access((SdsNominalRecordCandidate *)operator_record, 0, (SdsNominalRecordCandidate *)class_record, (SdsTypeHeaderCandidate *)access_level, access_flags, nullptr, 0);
    copy_words8(&operator_type, &operator_record[3].kind_or_flags);
    callee_node = make_symbol_value(operator_record, &operator_type, 0);
    argument_tree = (SdsNodeCandidate *)cxx_resolve_member_call((SdsNominalRecordCandidate **)&operator_record, &callee_node->type_header, 0, object_node, (SdsNominalRecordCandidate *)access_level, 0);
    diagnostic_function_symbol = (int)operator_record;
    *node_slot = bcall(argument_tree, callee_node);
    cxx_after_call(node_slot);
  }
  return 1;
}
