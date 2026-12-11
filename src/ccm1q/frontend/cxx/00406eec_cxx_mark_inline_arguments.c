/* 00406eec cxx_mark_inline_arguments (READ: IDA. Marks actual arguments that need temporaries when an inline body uses their formals. The single external caller discards EAX.) */
#include "ccm1q_raw.h"
extern int poll_break(void) __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int __cdecl find_flagged_symbol(int, int, int) __asm__("FUN_00406dae");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl cxx_mark_inline_arguments(const SdsNodeCandidate *expression, SdsNominalRecordCandidate *const *formals, int *needs_temporary, int argument_count) __asm__("FUN_00406eec");

void __cdecl cxx_mark_inline_arguments(const SdsNodeCandidate *expression, SdsNominalRecordCandidate *const *formals, int *needs_temporary, int argument_count)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  if ( !expression )
    return;

  cxx_mark_inline_arguments((const SdsNodeCandidate *)expression->pending_effects_10, formals, needs_temporary, argument_count);
  SdsNominalRecordCandidate *symbol;
  const int use = find_flagged_symbol((int)expression, (int)&symbol, 0x200);
  if ( use == 2 && ((const SdsNodeCandidate *)expression->value_or_left_1c)->opcode == 9 )
    return;
  if ( use == 1 || use == 2 )
  {
    for ( int index = 0; index < argument_count; ++index )
    {
      if ( formals[index] == symbol )
      {
        needs_temporary[index] = 1;
        break;
      }
    }
  }

  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 )
    return;
  if ( (backend_opcode_class_flags[opcode] & 4) != 0 )
  {
    /* Preserve the original right-first handling of the destination operand. */
    cxx_mark_inline_arguments((const SdsNodeCandidate *)expression->value_hi_or_right_20, formals, needs_temporary, argument_count);
    const SdsNodeCandidate *left = (const SdsNodeCandidate *)expression->value_or_left_1c;
    const int destination_use = find_flagged_symbol((int)left, (int)&symbol, 0x200);
    if ( destination_use == 0 || destination_use == 1 )
      cxx_mark_inline_arguments(left, formals, needs_temporary, argument_count);
    else if ( destination_use == 2 )
    {
      for ( int index = 0; index < argument_count; ++index )
      {
        if ( formals[index] == symbol )
        {
          needs_temporary[index] = 1;
          return;
        }
      }
    }
    return;
  }
  cxx_mark_inline_arguments((const SdsNodeCandidate *)expression->value_or_left_1c, formals, needs_temporary, argument_count);
  if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
    cxx_mark_inline_arguments((const SdsNodeCandidate *)expression->value_hi_or_right_20, formals, needs_temporary, argument_count);
  if ( opcode == 96 || opcode == 97 )
    cxx_mark_inline_arguments((const SdsNodeCandidate *)expression->flags_or_third_24, formals, needs_temporary, argument_count);
}
