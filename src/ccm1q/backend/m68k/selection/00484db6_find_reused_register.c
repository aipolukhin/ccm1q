/* 00484db6 find_reused_register (READ: the register of a reuse entry holding the same expression (not busy, no volatile seen, not used by the expression root); an indirection of a register base retried through the entries of that base; mode 0 claims it (claim_reused_register), 2 refuses a taken one; -1 none (constants under crunching_stack_pop, register nodes, address nodes unless reuse_address_nodes)) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern char crunching_stack_pop __asm__("DAT_004bc460");
extern char reuse_address_nodes __asm__("DAT_004ac110");
extern int compare_saw_volatile __asm__("DAT_004bb8ac");
extern int __cdecl claim_reused_register(unsigned int, __int16, int) __asm__("FUN_004851e0");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int registers_taken __asm__("DAT_004bdc24");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern int __cdecl tree_uses_register_mask(SdsNodeCandidate *node, int) __asm__("FUN_00420a89");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern void __cdecl claim_reused_registers_in_tree(unsigned int, int, int, int) __asm__("FUN_00485312");
int __cdecl find_reused_register(unsigned int searched_expression, int skip_search, int lookup_mode, int context_opcode, int operand_in_place) __asm__("FUN_00484db6");

int __cdecl find_reused_register(unsigned int searched_expression, int skip_search, int lookup_mode, int context_opcode, int operand_in_place)
{
  int result; // eax
  SdsReuseEntryCandidate *rebased_entry; // [esp+14h] [ebp-24h]
  _DWORD base_type[2]; // [esp+18h] [ebp-20h] BYREF
  int base_register; // [esp+20h] [ebp-18h]
  SdsNodeCandidate *base_copy; // [esp+24h] [ebp-14h]
  SdsNodeCandidate *rebased_expression; // [esp+28h] [ebp-10h]
  SdsReuseEntryCandidate *entry; // [esp+2Ch] [ebp-Ch]
  SdsReuseEntryCandidate *entry_cursor; // [esp+30h] [ebp-8h]
  int expression_opcode; // [esp+34h] [ebp-4h]

  if ( !reuse_entries )
    return -1;
  if ( context_opcode == 59 && operand_in_place )
    return -1;
  expression_opcode = *(char *)(searched_expression + 10);
  switch ( expression_opcode )
  {
    case 8:
      if ( (*(_WORD *)(searched_expression + 8) & 8) != 0 || context_opcode == 33 )
        goto LABEL_24;
      if ( context_opcode == 93 || context_opcode == 92 )
      {
        result = -1;
      }
      else if ( crunching_stack_pop )
      {
        result = -1;
      }
      else
      {
        if ( context_opcode != 57 && context_opcode != 58 || operand_in_place )
          goto LABEL_24;
        result = -1;
      }
      break;
    case 10:
      result = -1;
      break;
    case 12:
    case 13:
      if ( reuse_address_nodes )
        goto LABEL_24;
      result = -1;
      break;
    default:
LABEL_24:
      if ( !skip_search )
      {
        for ( entry_cursor = reuse_entries; entry_cursor; entry_cursor = entry->next )
        {
          entry = entry_cursor;
          compare_saw_volatile = 0;
          if ( (register_masks[entry_cursor->register_id] & ccm_busy_register_mask) == 0
            && ccm_same_expression(searched_expression, (int)entry->expression)
            && !compare_saw_volatile
            && !tree_uses_register_mask((SdsNodeCandidate *)codegen_expression_root, entry->register_id) )
          {
            if ( !lookup_mode )
              claim_reused_register(searched_expression, entry->register_id, 0);
            if ( lookup_mode == 2
              && (register_masks[entry->register_id] & registers_taken) != 0 )
            {
              return -1;
            }
            else
            {
              return entry->register_id;
            }
          }
        }
        if ( expression_opcode == 19 && *(_BYTE *)(*(_DWORD *)(searched_expression + 28) + 10) == 10 )
        {
          base_register = *(_DWORD *)(*(_DWORD *)(searched_expression + 28) + 28);
          copy_words8(base_type, *(_DWORD **)(searched_expression + 28));
          for ( entry_cursor = reuse_entries; entry_cursor; entry_cursor = entry_cursor->next )
          {
            entry = entry_cursor;
            if ( entry_cursor->register_id == base_register )
            {
              base_copy = backend_copy_expression_node(entry->expression);
              copy_words8(base_copy, base_type);
              rebased_expression = backend_copy_expression_node((const void *)searched_expression);
              rebased_expression->value_or_left_1c = (unsigned int)base_copy;
              for ( rebased_entry = reuse_entries; rebased_entry; rebased_entry = rebased_entry->next )
              {
                compare_saw_volatile = 0;
                if ( (register_masks[rebased_entry->register_id] & ccm_busy_register_mask) == 0
                  && ccm_same_expression((int)rebased_expression, (int)rebased_entry->expression)
                  && !compare_saw_volatile
                  && !tree_uses_register_mask((SdsNodeCandidate *)codegen_expression_root, rebased_entry->register_id) )
                {
                  if ( !lookup_mode )
                    claim_reused_register(searched_expression, rebased_entry->register_id, 0);
                  if ( lookup_mode == 2
                    && (register_masks[rebased_entry->register_id] & registers_taken) != 0 )
                  {
                    return -1;
                  }
                  else
                  {
                    return rebased_entry->register_id;
                  }
                }
              }
            }
          }
        }
      }
      if ( lookup_mode )
      {
        result = -1;
      }
      else
      {
        if ( expression_opcode == 19 && (*(_WORD *)(searched_expression + 8) & 9) == 0 )
          claim_reused_registers_in_tree(*(_DWORD *)(searched_expression + 28), 0, *(char *)(searched_expression + 10), 1);
        result = -1;
      }
      break;
  }
  return result;
}
