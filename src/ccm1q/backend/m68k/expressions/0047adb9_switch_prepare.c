/* 0047adb9 switch_prepare (READ: the switch selector typed, the base subtracted (make_assignment 52 of a negated constant, codexp), compared to the limit (0x59) and branched to the default label; outputs the base and the bias sign; switch_direct calls it) */
#include "ccm1q_raw.h"
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl t_gror(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_00420119");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_negate(SdsNodeCandidate *node) __asm__("FUN_0048b28d");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern void __cdecl codexp(SdsRuleCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00421c63");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern void __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_0045008c");
extern char str_default[] __asm__("s_;_default_004ae2d8");
int __cdecl switch_prepare(int switch_action, unsigned int *base_out, _DWORD *bias_out, _DWORD *range) __asm__("FUN_0047adb9");

int __cdecl switch_prepare(int switch_action, unsigned int *base_out, _DWORD *bias_out, _DWORD *range)
{
  SdsNodeCandidate *tree_copy; // eax
  SdsNodeCandidate *base_constant; // eax
  SdsNodeCandidate *negated_base; // eax
  SdsNodeCandidate *limit_constant; // eax
  ccm1q_node_candidate *source; // [esp+Ch] [ebp-20h]
  SdsTypeHeaderCandidate *destination; // [esp+10h] [ebp-1Ch]
  SdsTypeHeaderCandidate target_type; // [esp+14h] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *type_header; // [esp+1Ch] [ebp-10h]
  SdsTypeHeaderCandidate *selector_copy; // [esp+20h] [ebp-Ch]
  unsigned int default_label; // [esp+24h] [ebp-8h]
  int bias; // [esp+28h] [ebp-4h]

  destination = *(SdsTypeHeaderCandidate **)(switch_action + 48);
  type_header = destination;
  if ( (destination->kind_qualifiers & 0xF) == 9 )
  {
    target_type.kind_qualifiers = enum_kind_code(type_header);
    target_type.derivation_count = 0;
    tree_copy = copy_expression_tree(destination);
    source = (ccm1q_node_candidate *)backend_convert_expression_type(tree_copy, &target_type);
    copy_words48((ccm1q_node_candidate *)destination, source);
    type_header = destination;
  }
  type_header->kind_qualifiers |= 0x20u;
  copy_words8(&target_type, type_header);
  *base_out = range[2];
  bias = range[1];
  if ( bias && *base_out )
  {
    if ( *range )
      *bias_out = -1;
    else
      *bias_out = 1;
  }
  else
  {
    *bias_out = 0;
  }
  if ( bias && !*range )
    t_gror(destination, bias);
  if ( *base_out )
  {
    selector_copy = (SdsTypeHeaderCandidate *)backend_copy_expression_node(destination);
    base_constant = make_typed_constant(*base_out, &target_type);
    negated_base = make_negate(base_constant);
    selector_copy = (SdsTypeHeaderCandidate *)make_assignment(52, (SdsNodeCandidate *)selector_copy, negated_base);
    codexp(nullptr, selector_copy);
  }
  if ( bias && *range )
    t_gror(destination, bias);
  selector_copy = (SdsTypeHeaderCandidate *)backend_copy_expression_node(destination);
  limit_constant = make_typed_constant(range[3], &target_type);
  selector_copy = (SdsTypeHeaderCandidate *)make_node(0x59u, (unsigned int)selector_copy, (unsigned int)limit_constant, &target_type);
  default_label = *(_DWORD *)(*(_DWORD *)(switch_action + 40) + 12);
  emit_conditional_branch(selector_copy, default_label, str_default);
  return bias;
}
