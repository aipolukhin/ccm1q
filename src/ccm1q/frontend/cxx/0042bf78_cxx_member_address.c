/* 0042bf78 cxx_member_address (READ: IDA. Builds an address expression for a class lvalue or both branches of a conditional lvalue. A temporary preserves the side effects of a shared address operand.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern int __cdecl cxx_is_class_conditional(const SdsNodeCandidate *) __asm__("FUN_0042c1dd");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_00455624");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, _BYTE *, SdsNodeCandidate *) __asm__("FUN_0040f033");
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
extern void __cdecl copy_words48(unsigned int *, const unsigned int *) __asm__("FUN_004291a0");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00489c3c");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern int __cdecl cxx_note_addressed_symbol(SdsNodeCandidate *, int) __asm__("FUN_0042e94b");
SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");

SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression)
{
  if ( expression->opcode == 19 )
    return make_address_of_function((int)expression);

  SdsTypeHeaderCandidate pointer_type;
  SdsNodeCandidate *address = cxx_find_indirection_operand(expression);
  if ( !address )
  {
    if ( !cxx_is_class_conditional(expression) )
      return make_address_of_function((int)expression);
    expression->value_hi_or_right_20 = (unsigned int)cxx_member_address((SdsNodeCandidate *)expression->value_hi_or_right_20);
    expression->flags_or_third_24 = (unsigned int)cxx_member_address((SdsNodeCandidate *)expression->flags_or_third_24);
    copy_words8((unsigned int *)&pointer_type, (const unsigned int *)&expression->type_header);
    make_pointer_type(&pointer_type, &expression->type_header);
    return expression;
  }

  make_pointer_type(&expression->type_header, &pointer_type);
  if ( has_side_effects((int)address) )
  {
    SdsNodeCandidate *temporary = (SdsNodeCandidate *)make_temporary(&pointer_type);
    SdsNodeCandidate *address_copy = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)address);
    _BYTE *temporary_copy = (_BYTE *)copy_expression_tree((_DWORD *)temporary);
    SdsNodeCandidate *assignment = make_assignment(51, temporary_copy, address_copy);
    SdsNodeCandidate *sequence = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)assignment, (_BYTE *)temporary);
    /* Preserve the original node address for expressions that share it. */
    copy_words48((unsigned int *)address, (const unsigned int *)sequence);
    address = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)temporary);
  }
  else
  {
    SdsNodeCandidate *address_copy = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)address);
    address = backend_convert_expression_type(address_copy, &pointer_type);
  }
  if ( address->opcode == 9 || address->opcode == 12 || address->opcode == 13 )
    cxx_note_addressed_symbol(address, 0);
  return (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)expression, (_BYTE *)address);
}
