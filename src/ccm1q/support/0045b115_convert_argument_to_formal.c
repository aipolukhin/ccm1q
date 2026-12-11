/* 0045b115 convert_argument_to_formal (READ: opt_recur's tail call: the value assigned to a formal (its node's type header) kept unless the formal is an enum (kind 9, no derivation) and the value an integer: then a CONVERT (25) over a node assignable to the enum (types_assignable) gives that node, and a constant (8) equal to one of the enum's enumerators (class 98 records of struct_descriptor's list; a descriptor of another kind the template error "uncastenum") gives its copy (copy_expression_tree) retyped as the enum. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
/* IDA 0045b115. The enum conversion checks the record-class byte at +0x14 and walks the enumerator list from
 * the pointer at +0x00. */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_uncastenum[] __asm__("s_uncastenum_004a8068");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
SdsNodeCandidate *__cdecl convert_argument_to_formal(_DWORD *formal, int argument_value) __asm__("FUN_0045b115");

SdsNodeCandidate *__cdecl convert_argument_to_formal(_DWORD *formal, int argument_value)
{
  SdsNodeCandidate *retyped; // [esp+Ch] [ebp-24h]
  SdsTypeDescriptorCandidate *enum_descriptor; // [esp+10h] [ebp-20h]
  int *enumerator; // [esp+14h] [ebp-1Ch]
  int constant_value; // [esp+18h] [ebp-18h]
  _DWORD *converted_inner; // [esp+1Ch] [ebp-14h]
  SdsTypeHeaderCandidate value_type; // [esp+20h] [ebp-10h] BYREF
  SdsTypeHeaderCandidate formal_type; // [esp+28h] [ebp-8h] BYREF

  copy_words8(&formal_type, formal);
  copy_words8(&value_type, (_DWORD *)argument_value);
  if ( formal_type.derivation_count || (formal_type.kind_qualifiers & 0xF) != 9 || !ccm_header_is_integer(&value_type) )
    return (SdsNodeCandidate *)argument_value;
  if ( *(_BYTE *)(argument_value + 10) == 25 )
  {
    converted_inner = *(_DWORD **)(argument_value + 28);
    copy_words8(&value_type, converted_inner);
    if ( types_assignable(&formal_type, &value_type, 0) )
      return (SdsNodeCandidate *)converted_inner;
    return (SdsNodeCandidate *)argument_value;
  }
  if ( *(_BYTE *)(argument_value + 10) != 8 )
    return (SdsNodeCandidate *)argument_value;
  enum_descriptor = struct_descriptor(&formal_type);
  constant_value = *(_DWORD *)(argument_value + 28);
  if ( enum_descriptor->unknown_0c[8] != 120 )
    ccm_template_error(str_uncastenum);
  for ( enumerator = *(int **)enum_descriptor->unknown_00; enumerator && *((_BYTE *)enumerator + 20) == 98 && enumerator[1] != constant_value; enumerator = (int *)*enumerator )
    ;
  if ( !enumerator || *((_BYTE *)enumerator + 20) != 98 )
    return (SdsNodeCandidate *)argument_value;
  retyped = copy_expression_tree((_DWORD *)argument_value);
  copy_words8(retyped, &formal_type);
  return retyped;
}
