/* 00461dfb rfind_objects (BINARY_PREFIX: strings rfind_objects - ...) */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern unsigned int __cdecl object_owner(SdsNodeCandidate *node) __asm__("FUN_00462ebc");
extern BOOL __cdecl type_base_code_scalar(SdsTypeHeaderCandidate *) __asm__("FUN_00485d71");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl count_alias_use_26(unsigned int alias_class, SdsNodeCandidate *expression_or_null) __asm__("FUN_004627b7");
extern SdsNodeCandidate *__cdecl count_type_class_use(SdsNodeCandidate *type_header) __asm__("FUN_0046267a");
extern void __cdecl note_use_multiplicity(SdsNodeCandidate *expression_or_null, void *owner_identity, int) __asm__("FUN_00462618");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern void __cdecl note_use_related(SdsNodeCandidate *expression, SdsSourceScopeOwnerCandidate *owner_or_null, unsigned int mode) __asm__("FUN_004619e7");
extern void __cdecl note_use_routing_both(SdsNodeCandidate *expression_or_null, void *owner_identity, int) __asm__("FUN_00462523");
extern void __cdecl note_use_routing(SdsNodeCandidate *expression_or_null, void *owner_identity, int) __asm__("FUN_004624bb");
extern int __cdecl count_alias_use_25(unsigned int alias_class, SdsNodeCandidate *expression) __asm__("FUN_004626c3");
extern unsigned int char_type_class __asm__("DAT_004bc454");
extern int __cdecl count_alias_use_27(unsigned int alias_class, SdsNodeCandidate *expression) __asm__("FUN_004627fd");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_rfind_objects_bad_post_pre[] __asm__("s_rfind_objects_-_bad_post-pre_004a86f8");
extern void __cdecl note_use_related_both(SdsNodeCandidate *expression_or_null, SdsSourceScopeOwnerCandidate *owner_identity, int) __asm__("FUN_00462591");
extern void *current_use_context __asm__("DAT_004b8790");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
int __cdecl rfind_objects(SdsNodeCandidate *tree_node, int parent_opcode, int grand_opcode, SdsNodeCandidate *indirection, int access_opcode, int access_kind) __asm__("FUN_00461dfb");

int __cdecl rfind_objects(SdsNodeCandidate *tree_node, int parent_opcode, int grand_opcode, SdsNodeCandidate *indirection, int access_opcode, int access_kind)
{
  unsigned int indirection_class; // eax
  unsigned int register_class; // eax
  unsigned int incremented_class; // eax
  unsigned int indirect_class; // eax
  int condition_size; // eax
  int then_size; // eax
  int else_size; // eax
  int indirect_size; // eax
  int left_size; // eax
  int right_size; // eax
  int *class_use; // [esp+14h] [ebp-64h]
  unsigned int node_class; // [esp+18h] [ebp-60h]
  int operand_class; // [esp+1Ch] [ebp-5Ch]
  BOOL bare_operands; // [esp+20h] [ebp-58h]
  SdsTypeHeaderCandidate node_copy[6]; // [esp+24h] [ebp-54h] BYREF
  SdsSourceScopeOwnerCandidate *polymorphic_payload; // [esp+54h] [ebp-24h]
  SdsTypeHeaderCandidate *incremented_operand; // [esp+58h] [ebp-20h]
  unsigned int indirect_operand; // [esp+5Ch] [ebp-1Ch]
  unsigned int operand_owner; // [esp+60h] [ebp-18h]
  unsigned int owner_again; // [esp+64h] [ebp-14h]
  unsigned int mode; // [esp+68h] [ebp-10h]
  SdsSourceScopeOwnerCandidate *owner_or_null; // [esp+6Ch] [ebp-Ch]
  int size_sum; // [esp+70h] [ebp-8h]
  int opcode; // [esp+74h] [ebp-4h]

  if ( !tree_node )
    return 0;
  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( tree_node->opcode == 50 )
    size_sum = 0;
  else
    size_sum = sizeof_units(&tree_node->type_header);
  opcode = (char)tree_node->opcode;
  owner_or_null = (SdsSourceScopeOwnerCandidate *)object_owner(tree_node);
  if ( owner_or_null )
  {
    mode = opcode == 9 && indirection && parent_opcode != 19 && !type_base_code_scalar(&tree_node->type_header);
    if ( indirection && parent_opcode == 19 && (backend_opcode_class_flags[access_opcode] & 0x84) != 0 )
    {
      if ( owner_or_null->memory_alias_class_28 || owner_or_null->membership_index_20 == -1 )
      {
        if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 )
        {
          owner_again = object_owner(tree_node);
          if ( owner_again )
          {
            if ( !*(_DWORD *)(owner_again + 40) )
            {
              indirection_class = backend_type_class(&indirection->type_header);
              count_alias_use_26(indirection_class, indirection);
              if ( access_opcode != 51 || access_kind != 4 )
              {
                count_type_class_use(indirection);
                note_use_multiplicity(tree_node, owner_or_null, mode);
              }
            }
          }
        }
      }
      else
      {
        note_use_related(tree_node, owner_or_null, mode);
        if ( access_opcode == 51 )
        {
          if ( access_kind != 4 )
          {
            note_use_routing_both(tree_node, owner_or_null, mode);
            note_use_multiplicity(tree_node, owner_or_null, mode);
          }
        }
        else
        {
          note_use_routing(tree_node, owner_or_null, mode);
          note_use_multiplicity(tree_node, owner_or_null, mode);
        }
      }
    }
    else if ( indirection )
    {
      if ( owner_or_null->membership_index_20 == -1 )
        count_type_class_use(indirection);
      else
        note_use_routing(tree_node, owner_or_null, mode);
    }
    note_use_multiplicity(tree_node, owner_or_null, mode);
  }
  else if ( opcode == 10 )
  {
    count_type_class_use(tree_node);
    if ( (backend_opcode_class_flags[parent_opcode] & 0x84) != 0 )
    {
      register_class = backend_type_class(&tree_node->type_header);
      count_alias_use_26(register_class, tree_node);
    }
  }
  if ( (backend_opcode_class_flags[opcode] & 2) != 0 )
  {
    count_alias_use_25(char_type_class, tree_node);
    count_alias_use_27(char_type_class, tree_node);
  }
  if ( opcode == 19 )
  {
    if ( (tree_node->flags_candidate & 0x30) != 0 )
    {
      incremented_operand = (SdsTypeHeaderCandidate *)tree_node->value_or_left_1c;
      polymorphic_payload = (SdsSourceScopeOwnerCandidate *)incremented_operand[3].derivation_table[1].polymorphic_payload;
      if ( !polymorphic_payload )
        ccm_template_error(str_rfind_objects_bad_post_pre);
      if ( polymorphic_payload->membership_index_20 == -1 )
      {
        incremented_class = backend_type_class(incremented_operand);
        count_alias_use_26(incremented_class, (SdsNodeCandidate *)incremented_operand);
      }
      else
      {
        note_use_related_both((SdsNodeCandidate *)incremented_operand, polymorphic_payload, 0);
        note_use_multiplicity((SdsNodeCandidate *)incremented_operand, polymorphic_payload, 0);
      }
    }
    indirect_operand = tree_node->value_or_left_1c;
    if ( (backend_opcode_class_flags[*(char *)(indirect_operand + 10)] & 0x10) == 0
      || (operand_owner = object_owner((SdsNodeCandidate *)indirect_operand)) == 0
      || *(_DWORD *)(operand_owner + 40) )
    {
      count_type_class_use(tree_node);
      if ( (backend_opcode_class_flags[parent_opcode] & 0x84) != 0 )
      {
        indirect_class = backend_type_class(&tree_node->type_header);
        count_alias_use_26(indirect_class, tree_node);
      }
    }
  }
  if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
  {
    qmemcpy(node_copy, tree_node, sizeof(node_copy));
    if ( opcode == 96 || opcode == 97 )
    {
      condition_size = rfind_objects((SdsNodeCandidate *)node_copy[3].derivation_table, opcode, parent_opcode, nullptr, 0, 0);
      size_sum += condition_size;
      then_size = rfind_objects(*(SdsNodeCandidate **)&node_copy[4].kind_qualifiers, opcode, parent_opcode, indirection, access_opcode, access_kind);
      size_sum += then_size;
      else_size = rfind_objects((SdsNodeCandidate *)node_copy[4].derivation_table, opcode, parent_opcode, indirection, access_opcode, access_kind);
      size_sum += else_size;
    }
    else
    {
      bare_operands = (backend_opcode_class_flags[opcode] & 0x86) != 0 || opcode == 33 || opcode == 49 || opcode == 50;
      if ( opcode == 19 )
      {
        indirect_size = rfind_objects((SdsNodeCandidate *)node_copy[3].derivation_table, 19, parent_opcode, tree_node, parent_opcode, grand_opcode);
        size_sum += indirect_size;
      }
      else
      {
        if ( bare_operands )
          left_size = rfind_objects((SdsNodeCandidate *)node_copy[3].derivation_table, opcode, parent_opcode, nullptr, 0, 0);
        else
          left_size = rfind_objects((SdsNodeCandidate *)node_copy[3].derivation_table, opcode, parent_opcode, indirection, access_opcode, access_kind);
        size_sum += left_size;
        if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
        {
          if ( bare_operands )
            right_size = rfind_objects(*(SdsNodeCandidate **)&node_copy[4].kind_qualifiers, 0, 0, nullptr, 0, 0);
          else
            right_size = rfind_objects(*(SdsNodeCandidate **)&node_copy[4].kind_qualifiers, opcode, parent_opcode, indirection, access_opcode, access_kind);
          size_sum += right_size;
        }
        if ( (backend_opcode_class_flags[opcode] & 0x84) != 0 )
        {
          node_class = backend_type_class(node_copy);
          operand_class = backend_type_class((SdsTypeHeaderCandidate *)node_copy[3].derivation_table);
          if ( operand_class != node_class )
          {
            for ( class_use = *((int **)current_use_context + 7); class_use && !class_use[3]; class_use = (int *)*class_use )
              ;
            if ( class_use && *((_BYTE *)class_use + 38) )
            {
              if ( chkalias(operand_class, class_use[3]) )
                count_alias_use_26(node_class, tree_node);
            }
          }
        }
      }
    }
  }
  return size_sum;
}
