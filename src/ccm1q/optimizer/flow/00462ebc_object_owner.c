/* 00462ebc object_owner (READ: rfind_objects' owner of a node: VARIABLE / variable address, a classed leaf, or an is_opc operator weighed by operand_cost; its access kind and pair (set_owner_access)) */
#include "ccm1q_raw.h"
extern char __cdecl alias_access_kind(int a1, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00462c01");
extern BOOL __cdecl type_base_code_is_768(_BYTE *) __asm__("FUN_00485d3e");
extern SdsSourceScopeOwnerCandidate *__cdecl ccm_get_expression_owner(SdsNodeCandidate *expression, signed __int8 flags, void *source_record) __asm__("FUN_00462843");
extern void __cdecl set_owner_access(int a1, char a2, _DWORD *a3, SdsNodeCandidate *expression, _DWORD *a5) __asm__("FUN_00462b5d");
extern _DWORD ccm1q_ref_004a4b70[42] __asm__("DAT_004a4b70");
extern int __cdecl is_variable_address(int a1, _DWORD *a2) __asm__("FUN_0043d689");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
extern int __cdecl leaf_operand_class(SdsNodeCandidate *node, void **payload_output) __asm__("FUN_0043d150");
extern char opt_29 __asm__("DAT_004be669");
extern char opt_2b __asm__("DAT_004be66b");
extern int __cdecl is_opc(int a1) __asm__("FUN_0043d3f7");
extern int __cdecl operand_cost(SdsNodeCandidate *node, void **payload_output, SdsCostPairCandidate *cost_output) __asm__("FUN_0043d523");
extern int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int ccm1q_ref_004a4c10 __asm__("DAT_004a4c10");
extern int ccm1q_ref_004a4c14 __asm__("DAT_004a4c14");
unsigned int __cdecl object_owner(SdsNodeCandidate *node) __asm__("FUN_00462ebc");

unsigned int __cdecl object_owner(SdsNodeCandidate *node)
{
  unsigned int payload_type_class; // eax
  int right_small; // [esp+Ch] [ebp-50h]
  int left_small; // [esp+10h] [ebp-4Ch]
  SdsCostPairCandidate coefficients; // [esp+14h] [ebp-48h] BYREF
  int right_weight; // [esp+1Ch] [ebp-40h]
  int left_weight; // [esp+20h] [ebp-3Ch]
  int right_class; // [esp+24h] [ebp-38h]
  int left_class; // [esp+28h] [ebp-34h]
  SdsCostPairCandidate cost_output; // [esp+2Ch] [ebp-30h] BYREF
  signed __int8 leaf_flags[4]; // [esp+34h] [ebp-28h]
  SdsNodeCandidate *expression; // [esp+38h] [ebp-24h]
  signed __int8 flags[4]; // [esp+3Ch] [ebp-20h]
  unsigned int node_owner; // [esp+40h] [ebp-1Ch]
  void *source_record; // [esp+44h] [ebp-18h] BYREF
  signed char access_kind;
  void *payload_output; // [esp+4Ch] [ebp-10h] BYREF
  int opcode; // [esp+50h] [ebp-Ch]
  unsigned int value_or_left_1c; // [esp+54h] [ebp-8h]
  int entry_size; // [esp+58h] [ebp-4h]

  if ( !node )
    return 0;
  node_owner = node->rewrite_owner_0c;
  opcode = (char)node->opcode;
  if ( node->opcode == 9
    || is_variable_address((int)node, &payload_output)
    && ((payload_type_class = backend_type_class((SdsTypeHeaderCandidate *)payload_output + 3),
         entry_size = class_size_bytes(payload_type_class),
         value_or_left_1c = node->value_or_left_1c,
         *(_BYTE *)(value_or_left_1c + 10) != 8)
     || (*(_WORD *)(value_or_left_1c + 8) & 8) != 0
     || (signed __int32)*(_DWORD *)(value_or_left_1c + 28) >= (signed __int32)entry_size
      ? (left_small = 0)
      : (left_small = 1),
        left_small
     || ((value_or_left_1c = node->value_hi_or_right_20, *(_BYTE *)(value_or_left_1c + 10) != 8)
      || (*(_WORD *)(value_or_left_1c + 8) & 8) != 0
      || (signed __int32)*(_DWORD *)(value_or_left_1c + 28) >= (signed __int32)entry_size
       ? (right_small = 0)
       : (right_small = 1),
         right_small)) )
  {
    if ( node->opcode == 9 )
    {
      payload_output = (void *)node->value_or_left_1c;
      expression = node;
    }
    else if ( *(_BYTE *)(node->value_hi_or_right_20 + 10) == 9 )
    {
      expression = (SdsNodeCandidate *)node->value_hi_or_right_20;
    }
    else
    {
      expression = (SdsNodeCandidate *)node->value_or_left_1c;
    }
    *((_DWORD *)payload_output + 2) |= 0x800000u;
    if ( type_base_code_is_768((_BYTE *)payload_output + 24) )
    {
      flags[0] = 32;
      access_kind = 19;
    }
    else
    {
      flags[0] = 4;
      access_kind = alias_access_kind((int)payload_output, (SdsTypeHeaderCandidate *)payload_output + 3);
    }
    if ( !node_owner )
    {
      node_owner = (unsigned int)ccm_get_expression_owner(expression, flags[0], payload_output);
      node->rewrite_owner_0c = node_owner;
    }
LABEL_27:
    set_owner_access(node_owner, access_kind, &ccm1q_ref_004a4b70[2 * access_kind], nullptr, nullptr);
    return node_owner;
  }
  if ( opt_2b )
  {
    access_kind = leaf_operand_class(node, &payload_output);
    if ( access_kind != -2 && access_kind != -1 )
    {
      if ( access_kind != 19 || opt_29 )
        leaf_flags[0] = 0;
      else
        leaf_flags[0] = 32;
      if ( !node_owner )
      {
        node_owner = (unsigned int)ccm_get_expression_owner(node, leaf_flags[0], payload_output);
        node->rewrite_owner_0c = node_owner;
      }
      goto LABEL_27;
    }
  }
  if ( !opt_2b || !is_opc((int)node) )
    return 0;
  left_class = operand_cost((SdsNodeCandidate *)node->value_or_left_1c, &payload_output, &coefficients);
  left_weight = weighted_cost(nullptr, &coefficients);
  if ( (backend_opcode_class_flags[opcode] & 0x20) != 0 )
  {
    right_class = -1;
    right_weight = 0;
    cost_output.first = 0;
    cost_output.second = 0;
  }
  else
  {
    right_class = operand_cost((SdsNodeCandidate *)node->value_hi_or_right_20, &source_record, &cost_output);
    right_weight = weighted_cost(nullptr, &cost_output);
  }
  if ( left_class != -2 && right_class != -2 )
  {
    if ( right_weight >= left_weight )
    {
      if ( right_weight <= left_weight )
      {
        if ( !node_owner )
        {
          node_owner = (unsigned int)ccm_get_expression_owner(node, 0, payload_output);
          node->rewrite_owner_0c = node_owner;
        }
        coefficients.first += cost_output.first;
        coefficients.second += cost_output.second;
        if ( !weighted_cost(nullptr, &coefficients) )
        {
          coefficients.first = 1;
          coefficients.second = 1;
        }
        set_owner_access(node_owner, 16, &coefficients, nullptr, nullptr);
      }
      else
      {
        if ( !node_owner )
        {
          node_owner = (unsigned int)ccm_get_expression_owner(node, 0, source_record);
          node->rewrite_owner_0c = node_owner;
        }
        coefficients.first += ccm1q_ref_004a4c10 + cost_output.first;
        coefficients.second += ccm1q_ref_004a4c14 + cost_output.second;
        set_owner_access(node_owner, 18, &coefficients, (SdsNodeCandidate *)node->value_hi_or_right_20, &cost_output);
      }
    }
    else
    {
      if ( !node_owner )
      {
        node_owner = (unsigned int)ccm_get_expression_owner(node, 0, payload_output);
        node->rewrite_owner_0c = node_owner;
      }
      cost_output.first += ccm1q_ref_004a4c10 + coefficients.first;
      cost_output.second += ccm1q_ref_004a4c14 + coefficients.second;
      set_owner_access(node_owner, 18, &cost_output, (SdsNodeCandidate *)node->value_or_left_1c, &coefficients);
    }
  }
  return node_owner;
}
