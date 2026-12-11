/* 00459663 split_calls (BINARY_PREFIX: strings split_calls - ...) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl split_conditional_values(int **, int *, void *, int, int *) __asm__("FUN_00459c2d");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_split_calls_1_bad_action_004a7fe4[] __asm__("s_split_calls(1)_-_bad_action_004a7fe4");
extern char str_split_calls_1_004a7fd4[] __asm__("s_split_calls_1_004a7fd4");
extern char str_split_calls_1_bad_action_004a8010[] __asm__("s_split_calls(1)_-_bad_action_004a8010");
extern char str_split_calls_1_004a8000[] __asm__("s_split_calls_1_004a8000");
extern _DWORD __cdecl split_calls_in_tree(int **, int *, int) __asm__("FUN_0045a397");
extern char str_split_calls_bad_action[] __asm__("s_split_calls_-_bad_action_004a8038");
extern char str_split_calls[] __asm__("s_split_calls_004a802c");
int __cdecl split_calls(int *block) __asm__("FUN_00459663");

int __cdecl split_calls(int *block)
{
  int expression_calls_split; // eax
  int exit_calls_split; // eax
  int *call_action; // [esp+24h] [ebp-4Ch]
  void *marked_exit_tree; // [esp+28h] [ebp-48h]
  int marked_exit_split; // [esp+2Ch] [ebp-44h] BYREF
  const void *resplit_exit; // [esp+30h] [ebp-40h]
  void *marked_expression_tree; // [esp+34h] [ebp-3Ch]
  int marked_expression_split; // [esp+38h] [ebp-38h] BYREF
  const void *resplit_expression; // [esp+3Ch] [ebp-34h]
  int *resplit_action; // [esp+40h] [ebp-30h]
  int *next_block; // [esp+44h] [ebp-2Ch]
  void *exit_tree; // [esp+48h] [ebp-28h]
  int exit_split; // [esp+4Ch] [ebp-24h] BYREF
  const void *split_exit; // [esp+50h] [ebp-20h]
  void *expression_tree; // [esp+54h] [ebp-1Ch]
  int expression_split; // [esp+58h] [ebp-18h] BYREF
  const void *split_expression; // [esp+5Ch] [ebp-14h]
  int *first_pass_action; // [esp+60h] [ebp-10h]
  int *first_pass_next_block; // [esp+64h] [ebp-Ch]
  int *first_block; // [esp+68h] [ebp-8h]
  int calls_pending; // [esp+6Ch] [ebp-4h]

  first_block = block;
  calls_pending = 0;
  while ( block )
  {
    first_pass_next_block = (int *)*block;
    for ( first_pass_action = (int *)block[4]; first_pass_action; first_pass_action = (int *)*first_pass_action )
    {
      switch ( *((_BYTE *)first_pass_action + 21) )
      {
        case 1:
          expression_tree = (void *)first_pass_action[6];
          expression_split = 0;
          split_expression = (const void *)split_conditional_values(&block, first_pass_action, expression_tree, 4, &expression_split);
          qmemcpy(expression_tree, split_expression, 0x30u);
          break;
        case 2:
        case 3:
          ccm_template_error(str_split_calls_1_bad_action_004a7fe4);
          break;
        case 0x17:
          switch ( *((_BYTE *)block + 36) )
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
              qmemcpy(exit_tree, split_exit, 0x30u);
              break;
            default:
              ccm_template_error(str_split_calls_1_004a7fd4);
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
          switch ( *((_BYTE *)resplit_action + 21) )
          {
            case 1:
              if ( (resplit_action[5] & 4) != 0 )
              {
                marked_expression_tree = (void *)resplit_action[6];
                marked_expression_split = 0;
                resplit_expression = (const void *)split_conditional_values(&block, resplit_action, marked_expression_tree, 4, &marked_expression_split);
                qmemcpy(marked_expression_tree, resplit_expression, 0x30u);
                if ( !marked_expression_split )
                  *((_BYTE *)resplit_action + 20) &= ~4u;
              }
              break;
            case 2:
            case 3:
              ccm_template_error(str_split_calls_1_bad_action_004a8010);
              break;
            case 0x17:
              switch ( *((_BYTE *)block + 36) )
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
                    qmemcpy(marked_exit_tree, resplit_exit, 0x30u);
                    if ( !marked_exit_split )
                      *((_BYTE *)resplit_action + 20) &= ~4u;
                  }
                  break;
                default:
                  ccm_template_error(str_split_calls_1_004a8000);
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
        switch ( *((_BYTE *)call_action + 21) )
        {
          case 1:
            if ( (call_action[5] & 4) != 0 )
            {
              *((_BYTE *)call_action + 20) &= ~4u;
              expression_calls_split = split_calls_in_tree(&block, call_action, call_action[6]);
              calls_pending |= expression_calls_split;
            }
            break;
          case 2:
          case 3:
            ccm_template_error(str_split_calls_bad_action);
            break;
          case 0x17:
            switch ( *((_BYTE *)block + 36) )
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
                  *((_BYTE *)call_action + 20) &= ~4u;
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
