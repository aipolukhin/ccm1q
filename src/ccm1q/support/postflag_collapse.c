#include "compiler_abi.h"
#include "options_file.h"
#include "address_increments.h"
#include "compiler_operators.h"
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern int __cdecl copy_ian_asn(int, void *source_context);
extern int lib_printf(const char *const Format, ...);
extern char str_postflag_collapse_action_index[];
extern int __cdecl ccm_same_expression(int, int);
extern char str_preflag_ba_last_action_index[];
extern int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern int __cdecl find_single_occurrence(SdsExpression *node, int);
extern char str_preflag_not_last_action_index[];
extern int __cdecl fold_expressions_all(int *, int, unsigned int *);
int __cdecl postflag_collapse(int *block_list);

int __cdecl postflag_collapse(int *block_list)
{
  int result;
  const ccm1q_expression_view *assignment_tree;
  int item_action;
  ccm1q_expression_view *first;
  SdsTypeHeader *second;
  int exit_tree;
  int exit_block;
  SdsExpression *occurrence_pattern;
  ccm1q_expression_view *occurrence;
  int read_action_tree;
  SdsExpression *use_tree;
  const ccm1q_expression_view *increment_read;
  SdsExpression *read_copy;
  ccm1q_u32 assigned_read;
  const ccm1q_expression_view *use_assignment;
  int read_address;
  ccm1q_expression_view *read_node;
  unsigned int *increment_item;
  unsigned int *neighbour_item;
  char neighbour_kind;
  SdsPendingAddressIncrement *pending_increment;
  int changed_word;

  result = compiler_options.optimize_expressions;
  if ( compiler_options.optimize_expressions )
  {
    for ( pending_increment = reset_counter_once(0); pending_increment; pending_increment = pending_increment->next )
    {
      if ( (pending_increment->flags & (SDS_INCREMENT_MATCHED | SDS_INCREMENT_EXPANDED)) != 0 )
      {
        increment_item = (unsigned int *)pending_increment->use_item;
        neighbour_kind = *(unsigned char *)(increment_item[4] + 21);
        if ( neighbour_kind != 28 && neighbour_kind != 29 )
        {
          neighbour_item = (unsigned int *)((pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 ? increment_item[2] : increment_item[1]);
          while ( neighbour_item )
          {
            neighbour_kind = *(unsigned char *)(neighbour_item[4] + 21);
            if ( neighbour_kind != 29 && neighbour_kind != 28 )
              break;
            if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
              neighbour_item = (unsigned int *)neighbour_item[2];
            else
              neighbour_item = (unsigned int *)neighbour_item[1];
          }
          if ( neighbour_item && (neighbour_kind == 1 || neighbour_kind == 2 || neighbour_kind == 3 || (pending_increment->flags & SDS_INCREMENT_BACKWARD) == 0 && neighbour_kind == 23) )
          {
            if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
            {
              use_assignment = *(const ccm1q_expression_view **)(neighbour_item[4] + 24);
              read_node = (ccm1q_expression_view *)pending_increment->indirection;
              read_address = *(unsigned int *)(read_node->value_or_left + 28);
              if ( (pending_increment->flags & SDS_INCREMENT_EXPANDED) != 0 )
                read_address = *(unsigned int *)(read_address + 28);
              if ( use_assignment->opcode == EXPR_ASSIGN )
              {
                assigned_read = use_assignment->value_or_left;
                if ( *(unsigned char *)(assigned_read + 10) == 19 )
                {
                  if ( ccm_same_expression(*(unsigned int *)(assigned_read + 28), read_address) )
                  {
                    *(unsigned char *)(neighbour_item[4] + 21) = 28;
                    read_copy = backend_copy_expression_node(read_node);
                    copy_words48(read_node, use_assignment);
                    read_node->value_or_left = (ccm1q_u32)read_copy;
                    copy_ian_asn((int)pending_increment->use_item, neighbour_item);
                    if ( compiler_options.dump_function_passes )
                      lib_printf(str_postflag_collapse_action_index, neighbour_item[6]);
                  }
                }
              }
            }
            else if ( neighbour_kind == 23 )
            {
              exit_block = neighbour_item[3];
              if ( *(unsigned char *)(exit_block + 36) == 3 )
              {
                exit_tree = *(unsigned int *)(exit_block + 48);
                if ( *(unsigned char *)(exit_tree + 10) == 18 )
                {
                  second = (SdsTypeHeader *)pending_increment->indirection;
                  first = *(ccm1q_expression_view **)(exit_tree + 28);
                  if ( first->opcode == EXPR_INDIRECTION )
                  {
                    if ( same_type_class((SdsTypeHeader *)first, second) )
                    {
                      if ( ccm_same_expression(first->value_or_left, second[3].derivation_table[3].polymorphic_payload) )
                      {
                        item_action = *(unsigned int *)((int)pending_increment->use_item + 16);
                        assignment_tree = *(const ccm1q_expression_view **)(item_action + 24);
                        if ( assignment_tree->opcode == EXPR_ASSIGN && (SdsTypeHeader *)assignment_tree->value_or_left == second )
                        {
                          *(unsigned char *)(item_action + 21) = 28;
                          copy_ian_asn((int)neighbour_item, pending_increment->use_item);
                          if ( compiler_options.dump_function_passes )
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
              use_tree = *(SdsExpression **)(neighbour_item[4] + 24);
              increment_read = (const ccm1q_expression_view *)pending_increment->indirection;
              read_action_tree = *(unsigned int *)(*(unsigned int *)((int)pending_increment->increment_item + 16) + 24);
              if ( *(unsigned char *)(read_action_tree + 10) == 11 && *(const ccm1q_expression_view **)(read_action_tree + 28) == increment_read )
              {
                occurrence_pattern = backend_copy_expression_node(increment_read);
                occurrence_pattern->value_or_left = (unsigned int)backend_copy_expression_node(*(const void **)(increment_read->value_or_left + 28));
                occurrence = (ccm1q_expression_view *)find_single_occurrence(use_tree, (int)occurrence_pattern);
                if ( occurrence )
                {
                  copy_words48(occurrence, increment_read);
                  *(unsigned char *)(*(unsigned int *)((int)pending_increment->increment_item + 16) + 21) = 28;
                  if ( compiler_options.dump_function_passes )
                    lib_printf(str_preflag_not_last_action_index, *(unsigned int *)((int)pending_increment->increment_item + 24));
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
