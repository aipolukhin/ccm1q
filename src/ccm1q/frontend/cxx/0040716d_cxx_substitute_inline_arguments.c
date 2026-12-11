/* 0040716d cxx_substitute_inline_arguments (READ: IDA. Rebinds symbol leaves or substitutes a fresh argument tree for reads of an inline formal, preserving the original type and expression flags.) */
#include "ccm1q_raw.h"
extern int poll_break(void) __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int __cdecl find_flagged_symbol(int, int, int) __asm__("FUN_00406dae");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
SdsNodeCandidate *__cdecl cxx_substitute_inline_arguments(SdsNodeCandidate *expression, SdsNominalRecordCandidate *const *formals, SdsNodeCandidate *const *arguments, int argument_count, int *replaced) __asm__("FUN_0040716d");

SdsNodeCandidate *__cdecl cxx_substitute_inline_arguments(SdsNodeCandidate *expression, SdsNominalRecordCandidate *const *formals, SdsNodeCandidate *const *arguments, int argument_count, int *replaced)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  *replaced = 0;
  if ( !expression )
    return nullptr;

  int child_replaced;
  SdsNodeCandidate *child = cxx_substitute_inline_arguments((SdsNodeCandidate *)expression->pending_effects_10, formals, arguments, argument_count, &child_replaced);
  if ( child_replaced )
    expression->pending_effects_10 = (unsigned int)child;
  SdsNominalRecordCandidate *symbol;
  const int use = find_flagged_symbol((int)expression, (int)&symbol, 0x200);
  if ( use == 1 && expression->opcode == 9 )
  {
    for ( int index = 0; index < argument_count; ++index )
    {
      if ( formals[index] == symbol )
      {
        const SdsNodeCandidate *address = (const SdsNodeCandidate *)arguments[index]->value_or_left_1c;
        SdsNominalRecordCandidate *argument_symbol = (SdsNominalRecordCandidate *)address->value_or_left_1c;
        expression->value_or_left_1c = (unsigned int)argument_symbol;
        argument_symbol->flags_08 |= 0x400;
        break;
      }
    }
  }
  else if ( use == 2 && ((const SdsNodeCandidate *)expression->value_or_left_1c)->opcode == 9 )
  {
    for ( int index = 0; index < argument_count; ++index )
    {
      if ( formals[index] == symbol )
      {
        *replaced = 1;
        SdsNodeCandidate *argument_copy = (SdsNodeCandidate *)copy_expression_tree((_DWORD *)arguments[index]);
        if ( (expression->flags_candidate & 4) != 0 )
        {
          argument_copy->flags_candidate |= 4;
          argument_copy->preserved_type_class_or_unknown_2c = expression->preserved_type_class_or_unknown_2c;
        }
        copy_words8((unsigned int *)&argument_copy->type_header, (const unsigned int *)&expression->type_header);
        return argument_copy;
      }
    }
  }

  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 )
    return expression;
  child = cxx_substitute_inline_arguments((SdsNodeCandidate *)expression->value_or_left_1c, formals, arguments, argument_count, &child_replaced);
  if ( child_replaced )
    expression->value_or_left_1c = (unsigned int)child;
  if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
  {
    child = cxx_substitute_inline_arguments((SdsNodeCandidate *)expression->value_hi_or_right_20, formals, arguments, argument_count, &child_replaced);
    if ( child_replaced )
      expression->value_hi_or_right_20 = (unsigned int)child;
  }
  if ( opcode == 96 || opcode == 97 )
  {
    child = cxx_substitute_inline_arguments((SdsNodeCandidate *)expression->flags_or_third_24, formals, arguments, argument_count, &child_replaced);
    if ( child_replaced )
      expression->flags_or_third_24 = (unsigned int)child;
  }
  return expression;
}
