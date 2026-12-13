#include "compiler_abi.h"
extern unsigned int __cdecl split_conditional_values(int **, int *, void *, int, int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_split_calls_1_bad_action[];
extern char str_split_calls_1[];
extern char str_split_calls_1_bad_action_3[];
extern char str_split_calls_1_3[];
extern unsigned int __cdecl split_calls_in_tree(int **, int *, int);
extern char str_split_calls_bad_action[];
extern char str_split_calls[];
int __cdecl split_calls(int *block);

int __cdecl split_calls(int *block)
{
  int expression_calls_split;
  int exit_calls_split;
  int *call_action;
  void *marked_exit_tree;
  int marked_exit_split;
  const void *resplit_exit;
  void *marked_expression_tree;
  int marked_expression_split;
  const void *resplit_expression;
  int *resplit_action;
  int *next_block;
  void *exit_tree;
  int exit_split;
  const void *split_exit;
  void *expression_tree;
  int expression_split;
  const void *split_expression;
  int *first_pass_action;
  int *first_pass_next_block;
  int *first_block;
  int calls_pending;

  first_block = block;
  calls_pending = 0;
  while ( block )
  {
    first_pass_next_block = (int *)*block;
    for ( first_pass_action = (int *)block[4]; first_pass_action; first_pass_action = (int *)*first_pass_action )
    {
      switch ( *((unsigned char *)first_pass_action + 21) )
      {
        case 1:
          expression_tree = (void *)first_pass_action[6];
          expression_split = 0;
          split_expression = (const void *)split_conditional_values(&block, first_pass_action, expression_tree, 4, &expression_split);
          ccm_copy_bytes_forward(expression_tree, split_expression, 0x30u);
          break;
        case 2:
        case 3:
          ccm_template_error(str_split_calls_1_bad_action);
          break;
        case 0x17:
          switch ( *((unsigned char *)block + 36) )
          {
            case 0:
            case 1:
            case 2:
            case 6:
            case 7:
              continue;
            case 3:
            case 4:
            case 5:
              exit_tree = (void *)block[12];
              exit_split = 0;
              split_exit = (const void *)split_conditional_values(&block, first_pass_action, exit_tree, 4, &exit_split);
              ccm_copy_bytes_forward(exit_tree, split_exit, 0x30u);
              break;
            default:
              ccm_template_error(str_split_calls_1);
              break;
          }
          break;
        default:
          continue;
      }
    }
    block = first_pass_next_block;
  }
  do
  {
    if ( calls_pending )
    {
      for ( block = first_block; block; block = next_block )
      {
        next_block = (int *)*block;
        for ( resplit_action = (int *)block[4]; resplit_action; resplit_action = (int *)*resplit_action )
        {
          switch ( *((unsigned char *)resplit_action + 21) )
          {
            case 1:
              if ( (resplit_action[5] & 4) != 0 )
              {
                marked_expression_tree = (void *)resplit_action[6];
                marked_expression_split = 0;
                resplit_expression = (const void *)split_conditional_values(&block, resplit_action, marked_expression_tree, 4, &marked_expression_split);
                ccm_copy_bytes_forward(marked_expression_tree, resplit_expression, 0x30u);
                if ( !marked_expression_split )
                  *((unsigned char *)resplit_action + 20) &= ~4u;
              }
              break;
            case 2:
            case 3:
              ccm_template_error(str_split_calls_1_bad_action_3);
              break;
            case 0x17:
              switch ( *((unsigned char *)block + 36) )
              {
                case 0:
                case 1:
                case 2:
                case 6:
                case 7:
                  continue;
                case 3:
                case 4:
                case 5:
                  if ( (resplit_action[5] & 4) != 0 )
                  {
                    marked_exit_tree = (void *)block[12];
                    marked_exit_split = 0;
                    resplit_exit = (const void *)split_conditional_values(&block, resplit_action, marked_exit_tree, 4, &marked_exit_split);
                    ccm_copy_bytes_forward(marked_exit_tree, resplit_exit, 0x30u);
                    if ( !marked_exit_split )
                      *((unsigned char *)resplit_action + 20) &= ~4u;
                  }
                  break;
                default:
                  ccm_template_error(str_split_calls_1_3);
                  break;
              }
              break;
            default:
              continue;
          }
        }
      }
    }
    calls_pending = 0;
    for ( block = first_block; block; block = next_block )
    {
      next_block = (int *)*block;
      for ( call_action = (int *)block[4]; call_action; call_action = (int *)*call_action )
      {
        switch ( *((unsigned char *)call_action + 21) )
        {
          case 1:
            if ( (call_action[5] & 4) != 0 )
            {
              *((unsigned char *)call_action + 20) &= ~4u;
              expression_calls_split = split_calls_in_tree(&block, call_action, call_action[6]);
              calls_pending |= expression_calls_split;
            }
            break;
          case 2:
          case 3:
            ccm_template_error(str_split_calls_bad_action);
            break;
          case 0x17:
            switch ( *((unsigned char *)block + 36) )
            {
              case 0:
              case 1:
              case 2:
              case 6:
              case 7:
                continue;
              case 3:
              case 4:
              case 5:
                if ( (call_action[5] & 4) != 0 )
                {
                  *((unsigned char *)call_action + 20) &= ~4u;
                  exit_calls_split = split_calls_in_tree(&block, call_action, block[12]);
                  calls_pending |= exit_calls_split;
                }
                break;
              default:
                ccm_template_error(str_split_calls);
                break;
            }
            break;
          default:
            continue;
        }
      }
    }
  }
  while ( calls_pending );
  return 1;
}
