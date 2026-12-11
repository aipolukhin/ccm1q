/* 00483a16 invalidate_reuse_through (READ: reuse entries invalidated for an expression and its indirections through registers or same expressions) */
#include "ccm1q_raw.h"
extern int __cdecl invalidate_reuse_of(int) __asm__("FUN_00483bfc");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *a1) __asm__("FUN_00455323");
extern int __cdecl types_compatible(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00489a91");
extern SdsNodeCandidate *__cdecl make_register_node(unsigned int a1, _DWORD *a2) __asm__("FUN_00455541");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *node_pool __asm__("DAT_004a2b28");
int __cdecl invalidate_reuse_through(int invalid_through) __asm__("FUN_00483a16");

int __cdecl invalidate_reuse_through(int invalid_through)
{
  int result; // eax
  SdsTypeHeaderCandidate register_type; // [esp+10h] [ebp-24h] BYREF
  _DWORD *operand; // [esp+18h] [ebp-1Ch]
  SdsReuseEntryCandidate *entry_match; // [esp+1Ch] [ebp-18h]
  SdsReuseEntryCandidate *entry; // [esp+20h] [ebp-14h]
  SdsNodeCandidate *operand_copy; // [esp+24h] [ebp-10h]
  int register_number; // [esp+28h] [ebp-Ch]
  SdsNodeCandidate *indirection_copy; // [esp+2Ch] [ebp-8h]
  int indirection_address; // [esp+30h] [ebp-4h]

  invalidate_reuse_of(invalid_through);
  indirection_address = invalid_through;
  result = *(char *)(invalid_through + 10);
  if ( result == 19 )
  {
    indirection_copy = nullptr;
    operand = *(_DWORD **)(indirection_address + 28);
    if ( *((_BYTE *)operand + 10) == 10 )
    {
      register_number = operand[7];
      copy_words8(&register_type, operand);
      result = (int)reuse_entries;
      for ( entry = reuse_entries; entry; entry = entry->next )
      {
        entry_match = entry;
        if ( entry->register_id == register_number && types_compatible(&register_type, &entry_match->expression->type_header) )
        {
          if ( indirection_copy )
          {
            copy_words48((ccm1q_node_candidate *)operand_copy, (const ccm1q_node_candidate *)entry_match->expression);
          }
          else
          {
            indirection_copy = backend_copy_expression_node((const void *)invalid_through);
            operand_copy = backend_copy_expression_node(entry_match->expression);
            indirection_copy->value_or_left_1c = (unsigned int)operand_copy;
          }
          copy_words8(operand_copy, &register_type);
          invalidate_reuse_of((int)indirection_copy);
        }
        result = (int)entry->next;
      }
    }
    else
    {
      result = (int)reuse_entries;
      for ( entry = reuse_entries; entry; entry = entry->next )
      {
        if ( ccm_same_expression((int)operand, (int)entry->expression) )
        {
          if ( indirection_copy )
          {
            operand_copy->value_or_left_1c = entry->register_id;
          }
          else
          {
            indirection_copy = backend_copy_expression_node((const void *)invalid_through);
            operand_copy = make_register_node(entry->register_id, *(_DWORD **)(invalid_through + 28));
            indirection_copy->value_or_left_1c = (unsigned int)operand_copy;
          }
          invalidate_reuse_through((int)indirection_copy);
        }
        result = (int)entry->next;
      }
    }
    if ( indirection_copy )
      return vfree((char *)node_pool, (unsigned int)indirection_copy);
  }
  return result;
}
