/* 0043d523 operand_cost (READ: an operand's leaf class with its cost pair (DAT_004a4b70 by class, DAT_004a4c10/14 per is_opc operator)) */
#include "ccm1q_raw.h"
extern int __cdecl leaf_operand_class(SdsNodeCandidate *node, void **payload_output) __asm__("FUN_0043d150");
extern int ccm1q_ref_004a4c10 __asm__("DAT_004a4c10");
extern int ccm1q_ref_004a4c14 __asm__("DAT_004a4c14");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl is_opc(int) __asm__("FUN_0043d3f7");
extern _DWORD ccm1q_ref_004a4b70[42] __asm__("DAT_004a4b70");
int __cdecl operand_cost(SdsNodeCandidate *node, void **payload_output, SdsCostPairCandidate *cost_output) __asm__("FUN_0043d523");

int __cdecl operand_cost(SdsNodeCandidate *node, void **payload_output, SdsCostPairCandidate *cost_output)
{
  int *table_pair; // eax
  int table_first; // ecx
  int table_second; // eax
  int second; // ecx
  int right_class; // [esp+Ch] [ebp-18h]
  SdsCostPairCandidate right_cost; // [esp+10h] [ebp-14h] BYREF
  SdsCostPairCandidate left_cost; // [esp+18h] [ebp-Ch] BYREF
  int leaf_class; // [esp+20h] [ebp-4h]

  leaf_class = leaf_operand_class(node, payload_output);
  if ( leaf_class == -2 )
  {
    if ( is_opc((int)node) )
    {
      leaf_class = operand_cost((SdsNodeCandidate *)node->value_or_left_1c, payload_output, &left_cost);
      if ( leaf_class == -2 )
        return -2;
      left_cost.first += ccm1q_ref_004a4c10;
      left_cost.second += ccm1q_ref_004a4c14;
      if ( (backend_opcode_class_flags[(char)node->opcode] & 0x20) == 0 )
      {
        if ( payload_output && *payload_output )
          right_class = operand_cost((SdsNodeCandidate *)node->value_hi_or_right_20, nullptr, &right_cost);
        else
          right_class = operand_cost((SdsNodeCandidate *)node->value_hi_or_right_20, payload_output, &right_cost);
        if ( right_class == -2 )
          return -2;
        left_cost.first += right_cost.first;
        left_cost.second += right_cost.second;
      }
      second = left_cost.second;
      cost_output->first = left_cost.first;
      cost_output->second = second;
      return 16;
    }
    else
    {
      return -2;
    }
  }
  else
  {
    if ( leaf_class == -1 )
    {
      cost_output->first = 0;
      cost_output->second = 0;
    }
    else
    {
      table_pair = &ccm1q_ref_004a4b70[2 * leaf_class];
      table_first = *table_pair;
      table_second = table_pair[1];
      cost_output->first = table_first;
      cost_output->second = table_second;
    }
    return leaf_class;
  }
}
