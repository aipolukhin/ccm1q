#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_find_extent_bn1_exit[];
extern char str_find_extent_bn2_exit[];
extern unsigned int __cdecl an_merge(int);
extern int __cdecl ccm_same_expression(int, int);
extern int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern unsigned int __cdecl an_exp(unsigned int);
extern int tail_match_svstk;
void *__cdecl find_extent(void *extent_out, int first_block, int second_block);

void *__cdecl find_extent(void *extent_out, int first_block, int second_block)
{
  char second_kind;
  char first_kind;
  int second_assign;
  int second_expression;
  int first_assign;
  int first_expression;
  SdsTypeHeader *first_variable;
  SdsTypeHeader *second_variable;
  SdsTypeHeader *second_indirection;
  SdsTypeHeader *first_indirection;
  SdsTypeHeader *second;
  SdsTypeHeader *first;
  unsigned char saved_extent[32];
  char second_exit_kind;
  char first_exit_kind;
  char pending_save_region;
  unsigned int extent[8];
  int second_action;
  int first_action;

  extent[1] = 0;
  pending_save_region = 0;
  first_exit_kind = *(unsigned char *)(first_block + 36);
  second_exit_kind = *(unsigned char *)(second_block + 36);
  switch ( first_exit_kind )
  {
    case 0:
    case 3:
    case 5:
    case 7:
      goto return_extent;
    case 1:
    case 2:
      goto compare_second_exit_kind;
    case 4:
    case 6:
      if ( second_exit_kind == first_exit_kind )
        goto compare_second_exit_kind;
      goto return_extent;
    default:
      ccm_template_error(str_find_extent_bn1_exit);
compare_second_exit_kind:
      switch ( second_exit_kind )
      {
        case 0:
        case 3:
        case 5:
        case 7:
          goto return_extent;
        case 1:
        case 2:
          break;
        case 4:
        case 6:
          if ( second_exit_kind != first_exit_kind )
            goto return_extent;
          break;
        default:
          ccm_template_error(str_find_extent_bn2_exit);
          break;
      }
      extent[2] = first_block;
      extent[4] = *(unsigned int *)(first_block + 56);
      extent[5] = second_block;
      extent[7] = *(unsigned int *)(second_block + 56);
      first_action = *(unsigned int *)(first_block + 20);
      second_action = *(unsigned int *)(second_block + 20);
      if ( first_exit_kind != 4 )
      {
        if ( first_exit_kind != 6 )
          goto scan_remaining_extent_actions;
        goto merge_first_extent_action;
      }
      first = *(SdsTypeHeader **)(first_block + 48);
      second = *(SdsTypeHeader **)(second_block + 48);
      if ( ccm_same_expression((int)first, (int)second) )
      {
merge_first_extent_action:
        extent[1] = 1;
        first_action = an_merge(first_action);
        extent[3] = first_action;
        second_action = an_merge(second_action);
        extent[6] = second_action;
        goto scan_remaining_extent_actions;
      }
      if ( CCM1Q_LOW_U8(first[1].derivation_index) != 20 )
        goto return_extent;
      if ( CCM1Q_LOW_U8(second[1].derivation_index) != 20 )
        goto return_extent;
      if ( !same_type_class(first, second) )
        goto return_extent;
      first_indirection = (SdsTypeHeader *)first[3].derivation_table;
      second_indirection = (SdsTypeHeader *)second[3].derivation_table;
      if ( CCM1Q_LOW_U8(first_indirection[1].derivation_index) != 19
        || CCM1Q_LOW_U8(second_indirection[1].derivation_index) != 19
        || !same_type_class(first_indirection, second_indirection)
        || (first_variable = (SdsTypeHeader *)first_indirection[3].derivation_table,
            second_variable = (SdsTypeHeader *)second_indirection[3].derivation_table,
            CCM1Q_LOW_U8(first_variable[1].derivation_index) != 9)
        || CCM1Q_LOW_U8(second_variable[1].derivation_index) != 9
        || !same_type_class(first_variable, second_variable)
        || (first_variable[3].derivation_table[1].kind_or_flags & second_variable[3].derivation_table[1].kind_or_flags & 0x400000) == 0
        || (first_expression = an_exp(first_action), second_expression = an_exp(second_action), !first_expression)
        || !second_expression
        || (first_assign = *(unsigned int *)(first_expression + 24), second_assign = *(unsigned int *)(second_expression + 24), *(unsigned char *)(first_assign + 10) != 51)
        || *(unsigned char *)(second_assign + 10) != 51
        || !ccm_same_expression(*(unsigned int *)(first_assign + 28), (int)first_indirection)
        || !ccm_same_expression(*(unsigned int *)(second_assign + 28), (int)second_indirection)
        || !ccm_same_expression(*(unsigned int *)(first_assign + 32), *(unsigned int *)(second_assign + 32)) )
      {
return_extent:
        ccm_copy_bytes_forward(extent_out, extent, 0x20u);
        return extent_out;
      }
      extent[1] = 2;
      first_action = an_merge(first_expression);
      extent[3] = first_action;
      second_action = an_merge(second_expression);
      extent[6] = second_action;
scan_remaining_extent_actions:
      first_action = an_exp(first_action);
      second_action = an_exp(second_action);
      while ( first_action && second_action )
      {
        first_kind = *(unsigned char *)(first_action + 21);
        second_kind = *(unsigned char *)(second_action + 21);
        if ( first_kind == 27 || first_kind == 26 || second_kind == 27 || second_kind == 26 )
        {
          if ( second_kind == first_kind )
          {
            if ( first_kind == 27 )
            {
              if ( pending_save_region )
              {
                first_action = 0;
              }
              else
              {
                ccm_copy_bytes_forward(saved_extent, extent, sizeof(saved_extent));
                pending_save_region = 1;
                tail_match_svstk = 1;
                ++extent[1];
                extent[3] = an_merge(first_action);
                extent[6] = an_merge(second_action);
                first_action = an_exp(extent[3]);
                second_action = an_exp(extent[6]);
              }
            }
            else if ( first_kind == 26 )
            {
              if ( pending_save_region )
              {
                pending_save_region = 0;
                ++extent[1];
                extent[3] = an_merge(first_action);
                extent[6] = an_merge(second_action);
                first_action = an_exp(extent[3]);
                second_action = an_exp(extent[6]);
              }
              else
              {
                first_action = 0;
              }
            }
          }
          else
          {
            first_action = 0;
          }
        }
        else if ( ccm_same_expression(*(unsigned int *)(first_action + 24), *(unsigned int *)(second_action + 24)) )
        {
          ++extent[1];
          extent[3] = an_merge(first_action);
          extent[6] = an_merge(second_action);
          first_action = an_exp(extent[3]);
          second_action = an_exp(extent[6]);
        }
        else
        {
          first_action = 0;
        }
      }
      if ( pending_save_region )
        ccm_copy_bytes_forward(extent_out, saved_extent, 0x20u);
      else
        ccm_copy_bytes_forward(extent_out, extent, 0x20u);
      return extent_out;
  }
}
