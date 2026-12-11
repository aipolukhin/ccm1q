/* 0047a669 switch_range (READ: the switch selector typed (an enumeration converted), its range's high bound compared (0x5b) and branched to the default label, the selector converted to the range's size and coded into the switch rules' register (codexp); switch_linear calls it) */
#include "ccm1q_raw.h"
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl t_gror(SdsTypeHeaderCandidate *type_header, _DWORD) __asm__("FUN_00420119");
extern int __cdecl integer_class_of_size(int object_size) __asm__("FUN_00486c62");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern void __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_0045008c");
extern char str_default[] __asm__("s_;_default_004ae2d8");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl switch_rules(int selector_class) __asm__("FUN_00470535");
extern void __cdecl codexp(SdsRuleCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00421c63");
extern int registers_taken __asm__("DAT_004bdc24");
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask) __asm__("FUN_00483d69");
int __cdecl switch_range(int switch_action, _DWORD *range) __asm__("FUN_0047a669");

int __cdecl switch_range(int switch_action, _DWORD *range)
{
  SdsNodeCandidate *tree_copy; // eax
  SdsNodeCandidate *limit_constant; // eax
  SdsRuleCandidate *switch_rule; // eax
  SdsNodeCandidate *converted_selector; // [esp-4h] [ebp-38h]
  ccm1q_node_candidate *source; // [esp+Ch] [ebp-28h]
  unsigned int new_mask; // [esp+10h] [ebp-24h]
  unsigned int high_bound; // [esp+14h] [ebp-20h]
  unsigned int old_mask; // [esp+14h] [ebp-20h]
  SdsNodeCandidate *node; // [esp+18h] [ebp-1Ch]
  SdsTypeHeaderCandidate target_type; // [esp+1Ch] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *type_header; // [esp+2Ch] [ebp-8h]
  SdsTypeHeaderCandidate *limit_compare; // [esp+30h] [ebp-4h]

  node = *(SdsNodeCandidate **)(switch_action + 48);
  type_header = &node->type_header;
  if ( (node->type_header.kind_qualifiers & 0xF) == 9 )
  {
    /* 0047a6a0–0047a6a3 selects a primitive integer with zero derivations. */
    target_type = (SdsTypeHeaderCandidate){
      .kind_qualifiers = enum_kind_code(type_header)
    };
    tree_copy = copy_expression_tree(node);
    source = (ccm1q_node_candidate *)backend_convert_expression_type(tree_copy, &target_type);
    copy_words48((ccm1q_node_candidate *)node, source);
    type_header = &node->type_header;
  }
  type_header->kind_qualifiers |= 0x20u;
  copy_words8(&target_type, type_header);
  if ( *range )
    t_gror(&node->type_header, *range);
  high_bound = range[1];
  if ( high_bound )
  {
    /* 0047a729–0047a73e sets a primitive unsigned kind with zero derivations.
     * Its derivation index and table do not participate in this conversion. */
    SdsTypeHeaderCandidate range_type = {
      .kind_qualifiers = integer_class_of_size(range[2]) | 0x20
    };
    limit_compare = (SdsTypeHeaderCandidate *)backend_copy_expression_node(node);
    limit_constant = make_typed_constant(high_bound, &target_type);
    limit_compare = (SdsTypeHeaderCandidate *)make_node(0x5Bu, (unsigned int)limit_compare, (unsigned int)limit_constant, int_type_header);
    emit_conditional_branch(limit_compare, *(_DWORD *)(*(_DWORD *)(switch_action + 40) + 12), str_default);
    old_mask = register_masks[node->value_or_left_1c];
    target_type = range_type;
    converted_selector = backend_convert_expression_type(node, &target_type);
    switch_rule = switch_rules(backend_type_class(&target_type));
    codexp(switch_rule, &converted_selector->type_header);
    registers_taken &= ~old_mask;
    new_mask = register_masks[node->value_or_left_1c];
    registers_taken |= new_mask;
    if ( ((old_mask ^ new_mask) & old_mask) != 0 )
      invalidate_dependency_mask(old_mask & (old_mask ^ new_mask));
  }
  return *range;
}
