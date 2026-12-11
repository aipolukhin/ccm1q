/* 004448fb can_fold_complex (READ: fold_complex's test: the definition's left without side effects, the exit LNOT(u) or a returned u, u the left (or the ASSIGN's right), the lifetime tests 00444b90/004443a5) */
#include "ccm1q_raw.h"
extern int __cdecl has_side_effects(int expression_address) __asm__("FUN_0040b7cf");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl statements_alias(int, _DWORD) __asm__("FUN_00444b90");
extern int __cdecl actions_between_have_kind2(int start_handle_address, int end_handle_address) __asm__("FUN_004443a5");
extern int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");
extern int __cdecl count_flagged_nodes(SdsNodeCandidate *node, __int16) __asm__("FUN_00420c5a");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern int __cdecl count_expression_occurrences(int, int) __asm__("FUN_00420b3b");
BOOL __cdecl can_fold_complex(int exit_block_address, int definition_handle, int assignment_address, SdsTypeHeaderCandidate **operand_out) __asm__("FUN_004448fb");

BOOL __cdecl can_fold_complex(int exit_block_address, int definition_handle, int assignment_address, SdsTypeHeaderCandidate **operand_out)
{
  const SdsCompilerBlockCandidate *exit_block = (const SdsCompilerBlockCandidate *)exit_block_address;
  SdsNodeCandidate *assignment = (SdsNodeCandidate *)assignment_address;
  SdsTypeHeaderCandidate assignment_type; // [esp+Ch] [ebp-8h] BYREF

  if ( has_side_effects(assignment->value_or_left_1c) )
    return 0;
  copy_words8(&assignment_type, &assignment->type_header);
  /* A conditional exit must test the logical negation of the candidate operand. */
  if ( exit_block->branch_kind_24 == 3 )
  {
    *operand_out = *(SdsTypeHeaderCandidate **)(exit_block_address + 48);
    if ( ((const SdsNodeCandidate *)*operand_out)->opcode == 18 )
    {
      *operand_out = (SdsTypeHeaderCandidate *)((const SdsNodeCandidate *)*operand_out)->value_or_left_1c;
      if ( ccm_same_expression((int)*operand_out, assignment->value_or_left_1c) )
      {
        if ( same_type_class(*operand_out, &assignment_type) && !count_flagged_nodes((SdsNodeCandidate *)*operand_out, 48) )
          return !statements_alias(definition_handle, (int)exit_block->source_context_1c) && !actions_between_have_kind2(definition_handle, (int)exit_block->source_context_1c);
      }
      if ( assignment->opcode == 51
        && ccm_same_expression((int)*operand_out, assignment->value_hi_or_right_20)
        && !count_expression_occurrences(assignment->value_hi_or_right_20, assignment->value_or_left_1c)
        && same_type_class(*operand_out, &assignment_type) )
      {
        return !statements_alias(definition_handle, (int)exit_block->source_context_1c) && !actions_between_have_kind2(definition_handle, (int)exit_block->source_context_1c);
      }
    }
    return 0;
  }
  if ( exit_block->branch_kind_24 != 4 )
    return 0;
  *operand_out = *(SdsTypeHeaderCandidate **)(exit_block_address + 48);
  if ( (!ccm_same_expression((int)*operand_out, assignment->value_or_left_1c)
     || !same_type_class(*operand_out, &assignment_type)
     || count_flagged_nodes((SdsNodeCandidate *)*operand_out, 48))
    && (assignment->opcode != 51
     || !ccm_same_expression((int)*operand_out, assignment->value_hi_or_right_20)
     || count_expression_occurrences(assignment->value_hi_or_right_20, assignment->value_or_left_1c)
     || !same_type_class(*operand_out, &assignment_type)) )
  {
    return 0;
  }
  return !statements_alias(definition_handle, (int)exit_block->source_context_1c) && !actions_between_have_kind2(definition_handle, (int)exit_block->source_context_1c);
}
