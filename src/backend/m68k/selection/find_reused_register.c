#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsReuseEntry *reuse_entries;
extern char crunching_stack_pop;
extern char reuse_address_nodes;
extern int compare_saw_volatile;
extern int __cdecl claim_reused_register(unsigned int, short, int);
extern unsigned int register_masks[24];
extern int registers_taken;
extern unsigned int ccm_busy_register_mask;
extern int __cdecl ccm_same_expression(int, int);
extern int __cdecl tree_uses_register_mask(SdsExpression *node, int);
extern SdsTypeHeader *codegen_expression_root;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern void __cdecl claim_reused_registers_in_tree(unsigned int, int, int, int);
int __cdecl find_reused_register(unsigned int searched_expression, int skip_search, int lookup_mode, int context_opcode, int operand_in_place);

int __cdecl find_reused_register(unsigned int searched_expression, int skip_search, int lookup_mode, int context_opcode, int operand_in_place)
{
  int result;
  SdsReuseEntry *rebased_entry;
  unsigned int base_type[2];
  int base_register;
  SdsExpression *base_copy;
  SdsExpression *rebased_expression;
  SdsReuseEntry *entry;
  SdsReuseEntry *entry_cursor;
  int expression_opcode;

  if ( !reuse_entries )
    return -1;
  if ( context_opcode == EXPR_CALL_WITH_RESULT_ADDRESS && operand_in_place )
    return -1;
  expression_opcode = (char)((const SdsExpression *)searched_expression)->opcode;
  switch ( expression_opcode )
  {
    case EXPR_CONSTANT:
      if ( (*(unsigned short *)(searched_expression + 8) & 8) != 0 || context_opcode == EXPR_PUSH_ARGUMENT )
        goto search_reused_values;
      if ( context_opcode == EXPR_INCREMENT_IN_PLACE || context_opcode == EXPR_DECREMENT_IN_PLACE )
      {
        result = -1;
      }
      else if ( crunching_stack_pop )
      {
        result = -1;
      }
      else
      {
        if ( context_opcode != EXPR_BIT_FIELD_EXTRACT && context_opcode != EXPR_BIT_FIELD_TEST || operand_in_place )
          goto search_reused_values;
        result = -1;
      }
      break;
    case EXPR_REGISTER:
      result = -1;
      break;
    case EXPR_SYMBOL:
    case EXPR_PC_RELATIVE_SYMBOL:
      if ( reuse_address_nodes )
        goto search_reused_values;
      result = -1;
      break;
    default:
search_reused_values:
      if ( !skip_search )
      {
        for ( entry_cursor = reuse_entries; entry_cursor; entry_cursor = entry->next )
        {
          entry = entry_cursor;
          compare_saw_volatile = 0;
          if ( (register_masks[entry_cursor->register_id] & ccm_busy_register_mask) == 0
            && ccm_same_expression(searched_expression, (int)entry->expression)
            && !compare_saw_volatile
            && !tree_uses_register_mask((SdsExpression *)codegen_expression_root, entry->register_id) )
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
        if ( expression_opcode == EXPR_INDIRECTION && *(unsigned char *)(*(unsigned int *)(searched_expression + 28) + 10) == 10 )
        {
          base_register = *(unsigned int *)(*(unsigned int *)(searched_expression + 28) + 28);
          copy_words8(base_type, *(unsigned int **)(searched_expression + 28));
          for ( entry_cursor = reuse_entries; entry_cursor; entry_cursor = entry_cursor->next )
          {
            entry = entry_cursor;
            if ( entry_cursor->register_id == base_register )
            {
              base_copy = backend_copy_expression_node(entry->expression);
              copy_words8(base_copy, base_type);
              rebased_expression = backend_copy_expression_node((const void *)searched_expression);
              rebased_expression->value_or_left = (unsigned int)base_copy;
              for ( rebased_entry = reuse_entries; rebased_entry; rebased_entry = rebased_entry->next )
              {
                compare_saw_volatile = 0;
                if ( (register_masks[rebased_entry->register_id] & ccm_busy_register_mask) == 0
                  && ccm_same_expression((int)rebased_expression, (int)rebased_entry->expression)
                  && !compare_saw_volatile
                  && !tree_uses_register_mask((SdsExpression *)codegen_expression_root, rebased_entry->register_id) )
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
        if ( expression_opcode == EXPR_INDIRECTION && (*(unsigned short *)(searched_expression + 8) & 9) == 0 )
          claim_reused_registers_in_tree(*(unsigned int *)(searched_expression + 28), 0, *(char *)(searched_expression + 10), 1);
        result = -1;
      }
      break;
  }
  return result;
}
