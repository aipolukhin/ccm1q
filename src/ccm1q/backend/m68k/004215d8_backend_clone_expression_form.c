/* 004215d8. Clone an expression form after resolving addressing forms that require rewriting,
 * subject to tracking mode. */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int __cdecl crunch(SdsNodeCandidate *node, SdsRuleCandidate *rule, int, int *, int, int *) __asm__("FUN_00421eaf");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int clone_dependency_mask __asm__("DAT_004bc45c");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern SdsNodeCandidate *__cdecl trkenr_value(int) __asm__("FUN_0048416e");
extern int registers_taken __asm__("DAT_004bdc24");
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int) __asm__("FUN_00420edd");
extern void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode) __asm__("FUN_0042101d");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern char clone_memory_class __asm__("DAT_004bc461");
extern unsigned int __cdecl alias_class_merge(int, int) __asm__("FUN_004840bc");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
SdsNodeCandidate *__cdecl backend_clone_expression_form(SdsNodeCandidate *clone_source, int tracking_mode) __asm__("FUN_004215d8");

SdsNodeCandidate *__cdecl backend_clone_expression_form(SdsNodeCandidate *clone_source, int tracking_mode)
{
  SdsNodeCandidate *scale_copy; // eax
  char merged_class; // [esp+Ch] [ebp-30h]
  ccm1q_u32 register_index; // [esp+10h] [ebp-2Ch]
  const void *index_right; // [esp+14h] [ebp-28h]
  _DWORD index_type[2]; // [esp+1Ch] [ebp-20h] BYREF
  _DWORD *index_left; // [esp+24h] [ebp-18h]
  SdsNodeCandidate *rebuilt_index; // [esp+28h] [ebp-14h]
  SdsNodeCandidate *operand_clone; // [esp+2Ch] [ebp-10h]
  SdsTypeHeaderCandidate *copy_type; // [esp+30h] [ebp-Ch]
  SdsNodeCandidate *node_copy; // [esp+34h] [ebp-8h]
  int opcode; // [esp+38h] [ebp-4h]

  if ( !clone_source )
    return nullptr;
  opcode = (char)clone_source->opcode;
  if ( (backend_opcode_class_flags[opcode] & 0x86) != 0 || opcode == 92 || opcode == 93 || opcode == 5 )
  {
    if ( tracking_mode )
      return nullptr;
    if ( opcode == 92 || opcode == 93 )
    {
      index_left = (_DWORD *)clone_source->value_or_left_1c;
      index_right = (const void *)clone_source->value_hi_or_right_20;
      copy_words8(index_type, index_left);
      rebuilt_index = make_node(0x34u, (unsigned int)index_left, (unsigned int)index_right, index_type);
      if ( opcode == 92 )
      {
        scale_copy = backend_copy_expression_node(index_right);
        scale_copy->value_or_left_1c = -scale_copy->value_or_left_1c;
        rebuilt_index = make_node(0x48u, (unsigned int)rebuilt_index, (unsigned int)scale_copy, index_type);
      }
      qmemcpy(clone_source, rebuilt_index, sizeof(SdsNodeCandidate));
      opcode = (char)clone_source->opcode;
    }
    crunch(clone_source, nullptr, 0, nullptr, 0, nullptr);
    opcode = (char)clone_source->opcode;
  }
  if ( opcode == 10 )
  {
    if ( tracking_mode )
    {
      register_index = clone_source->value_or_left_1c;
      if ( register_index == -1 )
        return nullptr;
      if ( (register_masks[register_index] & registers_taken) != 0 )
      {
        clone_dependency_mask |= register_masks[register_index];
      }
      else
      {
        clone_source = trkenr_value((int)clone_source);
        if ( !clone_source )
          return nullptr;
      }
    }
    else
    {
      ccm_walk_temporary_register_nodes((int)clone_source, (void (__cdecl *)(int, int))backend_materialize_expression, 0);
    }
  }
  node_copy = backend_copy_expression_node(clone_source);
  copy_type = &node_copy->type_header;
  opcode = (char)node_copy->opcode;
  if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
  {
    if ( tracking_mode
      && opcode == 19
      && (*(_WORD *)&copy_type[1].kind_qualifiers & 3) == 0
      && !ccm_qualifier_test(copy_type, 0x40u, 1u) )
    {
      if ( (*(_WORD *)&copy_type[1].kind_qualifiers & 4) != 0 )
        merged_class = (char)copy_type[5].derivation_table;
      else
        merged_class = backend_type_class(copy_type);
      clone_memory_class = alias_class_merge(clone_memory_class, merged_class);
    }
    operand_clone = backend_clone_expression_form((ccm1q_node_candidate *)clone_source->value_or_left_1c, tracking_mode);
    if ( tracking_mode && !operand_clone )
      return nullptr;
    node_copy->value_or_left_1c = (unsigned int)operand_clone;
    if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
    {
      operand_clone = backend_clone_expression_form((ccm1q_node_candidate *)clone_source->value_hi_or_right_20, tracking_mode);
      if ( tracking_mode && !operand_clone )
        return nullptr;
      node_copy->value_hi_or_right_20 = (unsigned int)operand_clone;
      if ( (backend_opcode_class_flags[opcode] & 0x40) == 0 )
      {
        operand_clone = backend_clone_expression_form((ccm1q_node_candidate *)clone_source->flags_or_third_24, tracking_mode);
        if ( tracking_mode && !operand_clone )
          return nullptr;
        node_copy->flags_or_third_24 = (unsigned int)operand_clone;
      }
    }
  }
  return node_copy;
}
