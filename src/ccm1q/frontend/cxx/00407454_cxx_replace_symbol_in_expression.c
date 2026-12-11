/* 00407454 cxx_replace_symbol_in_expression (READ: IDA. Walks pending expressions and operands, replacing each matching symbol node with its own clone of the replacement tree.) */
#include "ccm1q_raw.h"
extern int poll_break(void) __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
SdsNodeCandidate *__cdecl cxx_replace_symbol_in_expression(SdsNodeCandidate *expression, const SdsNominalRecordCandidate *symbol, SdsNodeCandidate *replacement, int *replaced) __asm__("FUN_00407454");

SdsNodeCandidate *__cdecl cxx_replace_symbol_in_expression(SdsNodeCandidate *expression, const SdsNominalRecordCandidate *symbol, SdsNodeCandidate *replacement, int *replaced)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  *replaced = 0;
  if ( !expression )
    return nullptr;

  int child_replaced;
  SdsNodeCandidate *child = cxx_replace_symbol_in_expression((SdsNodeCandidate *)expression->pending_effects_10, symbol, replacement, &child_replaced);
  if ( child_replaced )
    expression->pending_effects_10 = (unsigned int)child;
  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 )
  {
    if ( opcode == 9 && (SdsNominalRecordCandidate *)expression->value_or_left_1c == symbol )
    {
      *replaced = 1;
      return (SdsNodeCandidate *)copy_expression_tree((_DWORD *)replacement);
    }
    return expression;
  }
  child = cxx_replace_symbol_in_expression((SdsNodeCandidate *)expression->value_or_left_1c, symbol, replacement, &child_replaced);
  if ( child_replaced )
    expression->value_or_left_1c = (unsigned int)child;
  if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
  {
    child = cxx_replace_symbol_in_expression((SdsNodeCandidate *)expression->value_hi_or_right_20, symbol, replacement, &child_replaced);
    if ( child_replaced )
      expression->value_hi_or_right_20 = (unsigned int)child;
  }
  if ( opcode == 96 || opcode == 97 )
  {
    child = cxx_replace_symbol_in_expression((SdsNodeCandidate *)expression->flags_or_third_24, symbol, replacement, &child_replaced);
    if ( child_replaced )
      expression->flags_or_third_24 = (unsigned int)child;
  }
  return expression;
}
