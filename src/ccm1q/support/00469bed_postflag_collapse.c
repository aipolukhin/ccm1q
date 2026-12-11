/* 00469bed postflag_collapse (BINARY_PREFIX: strings Postflag_collapse - ...) */
#include "ccm1q_raw.h"
#include "address_increments.h"
extern char opt_67 __asm__("DAT_004be6a7");
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset) __asm__("FUN_00468dc0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *a1) __asm__("FUN_00455323");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int __cdecl copy_ian_asn(int a1, void *source_context) __asm__("FUN_00404aae");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_postflag_collapse_action_index[] __asm__("s_Postflag_collapse:_action_index:_004ac8d0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern char str_preflag_ba_last_action_index[] __asm__("s_Preflag,_BA_LAST:_action_index:_%_004ac920");
extern int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");
extern int __cdecl find_single_occurrence(SdsNodeCandidate *node, int a2) __asm__("FUN_00420bbd");
extern char str_preflag_not_last_action_index[] __asm__("s_Preflag,_not_last:_action_index:_004ac8f8");
extern int __cdecl fold_expressions_all(int *a1, int a2, _DWORD *a3) __asm__("FUN_004431d0");
int __cdecl postflag_collapse(int *block_list) __asm__("FUN_00469bed");

int __cdecl postflag_collapse(int *block_list)
{
  int result; // eax
  const ccm1q_node_candidate *assignment_tree; // [esp+14h] [ebp-60h]
  int item_action; // [esp+18h] [ebp-5Ch]
  ccm1q_node_candidate *first; // [esp+24h] [ebp-50h]
  SdsTypeHeaderCandidate *second; // [esp+28h] [ebp-4Ch]
  int exit_tree; // [esp+2Ch] [ebp-48h]
  int exit_block; // [esp+30h] [ebp-44h]
  SdsNodeCandidate *occurrence_pattern; // [esp+38h] [ebp-3Ch]
  ccm1q_node_candidate *occurrence; // [esp+3Ch] [ebp-38h]
  int read_action_tree; // [esp+40h] [ebp-34h]
  SdsNodeCandidate *use_tree; // [esp+44h] [ebp-30h]
  const ccm1q_node_candidate *increment_read; // [esp+48h] [ebp-2Ch]
  SdsNodeCandidate *read_copy; // [esp+4Ch] [ebp-28h]
  ccm1q_u32 assigned_read; // [esp+50h] [ebp-24h]
  const ccm1q_node_candidate *use_assignment; // [esp+54h] [ebp-20h]
  int read_address; // [esp+58h] [ebp-1Ch]
  ccm1q_node_candidate *read_node; // [esp+5Ch] [ebp-18h]
  _DWORD *increment_item; // [esp+60h] [ebp-14h]
  _DWORD *neighbour_item; // [esp+60h] [ebp-14h]
  char neighbour_kind; // [esp+64h] [ebp-10h]
  SdsPendingAddressIncrement *pending_increment; // [esp+6Ch] [ebp-8h]
  int changed_word; // [esp+70h] [ebp-4h] BYREF

  result = opt_67;
  if ( opt_67 )
  {
    for ( pending_increment = reset_counter_once(0); pending_increment; pending_increment = pending_increment->next )
    {
      if ( (pending_increment->flags & (SDS_INCREMENT_MATCHED | SDS_INCREMENT_EXPANDED)) != 0 )
      {
        increment_item = (_DWORD *)pending_increment->use_item;
        neighbour_kind = *(_BYTE *)(increment_item[4] + 21);
        if ( neighbour_kind != 28 && neighbour_kind != 29 )
        {
          neighbour_item = (_DWORD *)((pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 ? increment_item[2] : increment_item[1]);
          while ( neighbour_item )
          {
            neighbour_kind = *(_BYTE *)(neighbour_item[4] + 21);
            if ( neighbour_kind != 29 && neighbour_kind != 28 )
              break;
            if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
              neighbour_item = (_DWORD *)neighbour_item[2];
            else
              neighbour_item = (_DWORD *)neighbour_item[1];
          }
          if ( neighbour_item && (neighbour_kind == 1 || neighbour_kind == 2 || neighbour_kind == 3 || (pending_increment->flags & SDS_INCREMENT_BACKWARD) == 0 && neighbour_kind == 23) )
          {
            if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
            {
              use_assignment = *(const ccm1q_node_candidate **)(neighbour_item[4] + 24);
              read_node = (ccm1q_node_candidate *)pending_increment->indirection;
              read_address = *(_DWORD *)(read_node->value_or_left_1c + 28);
              if ( (pending_increment->flags & SDS_INCREMENT_EXPANDED) != 0 )
                read_address = *(_DWORD *)(read_address + 28);
              if ( use_assignment->opcode_0a == 51 )
              {
                assigned_read = use_assignment->value_or_left_1c;
                if ( *(_BYTE *)(assigned_read + 10) == 19 )
                {
                  if ( ccm_same_expression(*(_DWORD *)(assigned_read + 28), read_address) )
                  {
                    *(_BYTE *)(neighbour_item[4] + 21) = 28;
                    read_copy = backend_copy_expression_node(read_node);
                    copy_words48(read_node, use_assignment);
                    read_node->value_or_left_1c = (ccm1q_u32)read_copy;
                    copy_ian_asn((int)pending_increment->use_item, neighbour_item);
                    if ( opt_5b_function_dump )
                      lib_printf(str_postflag_collapse_action_index, neighbour_item[6]);
                  }
                }
              }
            }
            else if ( neighbour_kind == 23 )
            {
              exit_block = neighbour_item[3];
              if ( *(_BYTE *)(exit_block + 36) == 3 )
              {
                exit_tree = *(_DWORD *)(exit_block + 48);
                if ( *(_BYTE *)(exit_tree + 10) == 18 )
                {
                  second = (SdsTypeHeaderCandidate *)pending_increment->indirection;
                  first = *(ccm1q_node_candidate **)(exit_tree + 28);
                  if ( first->opcode_0a == 19 )
                  {
                    if ( same_type_class((SdsTypeHeaderCandidate *)first, second) )
                    {
                      if ( ccm_same_expression(first->value_or_left_1c, second[3].derivation_table[3].polymorphic_payload) )
                      {
                        item_action = *(_DWORD *)((int)pending_increment->use_item + 16);
                        assignment_tree = *(const ccm1q_node_candidate **)(item_action + 24);
                        if ( assignment_tree->opcode_0a == 51 && (SdsTypeHeaderCandidate *)assignment_tree->value_or_left_1c == second )
                        {
                          *(_BYTE *)(item_action + 21) = 28;
                          copy_ian_asn((int)neighbour_item, pending_increment->use_item);
                          if ( opt_5b_function_dump )
                            lib_printf(str_preflag_ba_last_action_index, neighbour_item[6]);
                          copy_words48(first, assignment_tree);
                        }
                      }
                    }
                  }
                }
              }
            }
            else
            {
              use_tree = *(SdsNodeCandidate **)(neighbour_item[4] + 24);
              increment_read = (const ccm1q_node_candidate *)pending_increment->indirection;
              read_action_tree = *(_DWORD *)(*(_DWORD *)((int)pending_increment->increment_item + 16) + 24);
              if ( *(_BYTE *)(read_action_tree + 10) == 11 && *(const ccm1q_node_candidate **)(read_action_tree + 28) == increment_read )
              {
                occurrence_pattern = backend_copy_expression_node(increment_read);
                occurrence_pattern->value_or_left_1c = (unsigned int)backend_copy_expression_node(*(const void **)(increment_read->value_or_left_1c + 28));
                occurrence = (ccm1q_node_candidate *)find_single_occurrence(use_tree, (int)occurrence_pattern);
                if ( occurrence )
                {
                  copy_words48(occurrence, increment_read);
                  *(_BYTE *)(*(_DWORD *)((int)pending_increment->increment_item + 16) + 21) = 28;
                  if ( opt_5b_function_dump )
                    lib_printf(str_preflag_not_last_action_index, *(_DWORD *)((int)pending_increment->increment_item + 24));
                  copy_ian_asn((int)pending_increment->use_item, pending_increment->increment_item);
                }
              }
            }
          }
        }
      }
    }
    do
      result = fold_expressions_all(block_list, 1, &changed_word);
    while ( result );
  }
  return result;
}
