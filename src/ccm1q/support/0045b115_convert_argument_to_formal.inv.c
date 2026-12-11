/* Inverse of convert_argument_to_formal (0045b115), from its code: the value kept unless the
   formal's type is an enum (kind 9, no derivation) and the value's an integer; then a CONVERT
   (25) whose operand is assignable to the enum (types_assignable) gives that operand, a
   constant (8) equal to an enumerator of the enum (a class 98 record on struct_descriptor's
   list) its copy (copy_expression_tree) retyped as the enum, any other value kept.  So the
   formal, the value and the result are a member when the code's rule gives that result: the
   result the value itself (kept), the CONVERT's operand, or a copy with the formal's type and
   the constant's word (inv_convert_argument_to_formal: 1, or 0; the copy's other words are
   copy_expression_tree's inverse's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl ccm_header_is_integer_caf(const void *header) __asm__("FUN_00485a6d");
extern int __cdecl types_assignable_caf(const void *first, const void *second, int mode) __asm__("FUN_004871ea");
extern unsigned int *__cdecl struct_descriptor_caf(const void *header) __asm__("FUN_00486495");

/* an enumerator of the enum with the word (the descriptor's class 98 records) */
static int enumerator_of(const InvType *formal, unsigned int word)
{
  const unsigned int *descriptor = struct_descriptor_caf(formal), *member;
  if ( !descriptor )
    return 0;
  for ( member = (const unsigned int *)descriptor[0]; member && ((const unsigned char *)member)[20] == 98; member = (const unsigned int *)member[0] )
    if ( member[1] == word )
      return 1;
  return 0;
}

int inv_convert_argument_to_formal(const InvType *formal, const InvNode *value, const InvNode *result)
{
  const InvType *value_type = (const InvType *)value;
  if ( formal->derivation_count || (formal->kind_qualifiers & 0xf) != 9 || !ccm_header_is_integer_caf(value_type) )
    return result == value;
  if ( value->opcode_0a == 25 )
    return result == (const InvNode *)value->left_1c ? types_assignable_caf(formal, (const void *)value->left_1c, 0) != 0 : result == value && !types_assignable_caf(formal, (const void *)value->left_1c, 0);
  if ( value->opcode_0a != 8 || !enumerator_of(formal, value->left_1c) )
    return result == value;
  return result != value && result->opcode_0a == 8 && result->left_1c == value->left_1c && !memcmp(result, formal, 8);
}
