/* 004250d5 crunch_node_operands (READ: an opcode 72 node with a negated right operand made 73 when parent_rules_for_opcode_73 is set (the negate removed); then crunch of the right operand (binary opcodes) and of the left (flags 16 for non-binary or class 0x84 opcodes)) */
#include "ccm1q_raw.h"
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int parent_rules_for_opcode_73 __asm__("DAT_004bd384");
extern int __cdecl crunch(ccm1q_node_candidate *node, SdsRuleCandidate *rule, int a3, int *a4, int a5, int *a6) __asm__("FUN_00421eaf");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl crunch_node_operands(SdsNodeCandidate *node) __asm__("FUN_004250d5");

void __cdecl crunch_node_operands(SdsNodeCandidate *node)
{
  _DWORD negate_type[2]; // [esp+14h] [ebp-40h] BYREF
  ccm1q_node_candidate *negated_operand; // [esp+1Ch] [ebp-38h]
  ccm1q_node_candidate *right_operand; // [esp+20h] [ebp-34h]
  ccm1q_node_candidate snapshot; // [esp+24h] [ebp-30h] BYREF

  copy_words48(&snapshot, (const ccm1q_node_candidate *)node);
  if ( snapshot.opcode_0a == 72 )
  {
    if ( parent_rules_for_opcode_73 )
    {
      right_operand = (ccm1q_node_candidate *)snapshot.high_or_right_20;
      if ( *(_BYTE *)(snapshot.high_or_right_20 + 10) == 16 )
      {
        snapshot.opcode_0a = 73;
        node->opcode = 73;
        negated_operand = right_operand;
        copy_words8(negate_type, right_operand);
        copy_words48(negated_operand, (const ccm1q_node_candidate *)negated_operand->value_or_left_1c);
        copy_words8(negated_operand, negate_type);
      }
    }
  }
  if ( (backend_opcode_class_flags[(char)snapshot.opcode_0a] & 0x40) != 0 )
    crunch(
      (ccm1q_node_candidate *)snapshot.high_or_right_20,
      nullptr,
      0,
      nullptr,
      (char)snapshot.opcode_0a,
      (int *)&snapshot.value_or_left_1c);
  if ( (backend_opcode_class_flags[(char)snapshot.opcode_0a] & 0x20) == 0 || (backend_opcode_class_flags[(char)snapshot.opcode_0a] & 0x84) != 0 )
    crunch(
      (ccm1q_node_candidate *)snapshot.value_or_left_1c,
      nullptr,
      16,
      nullptr,
      (char)snapshot.opcode_0a,
      nullptr);
  else
    crunch(
      (ccm1q_node_candidate *)snapshot.value_or_left_1c,
      nullptr,
      0,
      nullptr,
      (char)snapshot.opcode_0a,
      nullptr);
}
