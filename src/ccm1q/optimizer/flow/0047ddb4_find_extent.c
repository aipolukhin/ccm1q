/* 0047ddb4 find_extent (BINARY_PREFIX: strings find_extent - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_find_extent_bn1_exit[] __asm__("s_find_extent_-_bn1_exit_004ae744");
extern char str_find_extent_bn2_exit[] __asm__("s_find_extent_-_bn2_exit_004ae75c");
extern _DWORD __cdecl an_merge(int) __asm__("FUN_0047e5b3");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");
extern _DWORD __cdecl an_exp(_DWORD) __asm__("FUN_0047e4dd");
extern int tail_match_svstk __asm__("DAT_004b9cd0");
void *__cdecl find_extent(void *extent_out, int first_block, int second_block) __asm__("FUN_0047ddb4");

void *__cdecl find_extent(void *extent_out, int first_block, int second_block)
{
  char second_kind; // [esp+14h] [ebp-8Ch]
  char first_kind; // [esp+18h] [ebp-88h]
  int second_assign; // [esp+1Ch] [ebp-84h]
  int second_expression; // [esp+20h] [ebp-80h]
  int first_assign; // [esp+24h] [ebp-7Ch]
  int first_expression; // [esp+28h] [ebp-78h]
  SdsTypeHeaderCandidate *first_variable; // [esp+34h] [ebp-6Ch]
  SdsTypeHeaderCandidate *second_variable; // [esp+38h] [ebp-68h]
  SdsTypeHeaderCandidate *second_indirection; // [esp+3Ch] [ebp-64h]
  SdsTypeHeaderCandidate *first_indirection; // [esp+40h] [ebp-60h]
  SdsTypeHeaderCandidate *second; // [esp+44h] [ebp-5Ch]
  SdsTypeHeaderCandidate *first; // [esp+48h] [ebp-58h]
  _BYTE saved_extent[32]; // [esp+4Ch] [ebp-54h] BYREF
  char second_exit_kind; // [esp+6Ch] [ebp-34h]
  char first_exit_kind; // [esp+70h] [ebp-30h]
  char pending_save_region; // [esp+74h] [ebp-2Ch]
  _DWORD extent[8]; // [esp+78h] [ebp-28h] BYREF
  int second_action; // [esp+98h] [ebp-8h]
  int first_action; // [esp+9Ch] [ebp-4h]

  extent[1] = 0;
  pending_save_region = 0;
  first_exit_kind = *(_BYTE *)(first_block + 36);
  second_exit_kind = *(_BYTE *)(second_block + 36);
  switch ( first_exit_kind )
  {
    case 0:
    case 3:
    case 5:
    case 7:
      goto LABEL_7;
    case 1:
    case 2:
      goto LABEL_10;
    case 4:
    case 6:
      if ( second_exit_kind == first_exit_kind )
        goto LABEL_10;
      goto LABEL_7;
    default:
      ccm_template_error(str_find_extent_bn1_exit);
LABEL_10:
      switch ( second_exit_kind )
      {
        case 0:
        case 3:
        case 5:
        case 7:
          goto LABEL_7;
        case 1:
        case 2:
          break;
        case 4:
        case 6:
          if ( second_exit_kind != first_exit_kind )
            goto LABEL_7;
          break;
        default:
          ccm_template_error(str_find_extent_bn2_exit);
          break;
      }
      extent[2] = first_block;
      extent[4] = *(_DWORD *)(first_block + 56);
      extent[5] = second_block;
      extent[7] = *(_DWORD *)(second_block + 56);
      first_action = *(_DWORD *)(first_block + 20);
      second_action = *(_DWORD *)(second_block + 20);
      if ( first_exit_kind != 4 )
      {
        if ( first_exit_kind != 6 )
          goto LABEL_39;
        goto LABEL_38;
      }
      first = *(SdsTypeHeaderCandidate **)(first_block + 48);
      second = *(SdsTypeHeaderCandidate **)(second_block + 48);
      if ( ccm_same_expression((int)first, (int)second) )
      {
LABEL_38:
        extent[1] = 1;
        first_action = an_merge(first_action);
        extent[3] = first_action;
        second_action = an_merge(second_action);
        extent[6] = second_action;
        goto LABEL_39;
      }
      if ( LOBYTE(first[1].derivation_index) != 20 )
        goto LABEL_7;
      if ( LOBYTE(second[1].derivation_index) != 20 )
        goto LABEL_7;
      if ( !same_type_class(first, second) )
        goto LABEL_7;
      first_indirection = (SdsTypeHeaderCandidate *)first[3].derivation_table;
      second_indirection = (SdsTypeHeaderCandidate *)second[3].derivation_table;
      if ( LOBYTE(first_indirection[1].derivation_index) != 19
        || LOBYTE(second_indirection[1].derivation_index) != 19
        || !same_type_class(first_indirection, second_indirection)
        || (first_variable = (SdsTypeHeaderCandidate *)first_indirection[3].derivation_table,
            second_variable = (SdsTypeHeaderCandidate *)second_indirection[3].derivation_table,
            LOBYTE(first_variable[1].derivation_index) != 9)
        || LOBYTE(second_variable[1].derivation_index) != 9
        || !same_type_class(first_variable, second_variable)
        || (first_variable[3].derivation_table[1].kind_or_flags & second_variable[3].derivation_table[1].kind_or_flags & 0x400000) == 0
        || (first_expression = an_exp(first_action), second_expression = an_exp(second_action), !first_expression)
        || !second_expression
        || (first_assign = *(_DWORD *)(first_expression + 24), second_assign = *(_DWORD *)(second_expression + 24), *(_BYTE *)(first_assign + 10) != 51)
        || *(_BYTE *)(second_assign + 10) != 51
        || !ccm_same_expression(*(_DWORD *)(first_assign + 28), (int)first_indirection)
        || !ccm_same_expression(*(_DWORD *)(second_assign + 28), (int)second_indirection)
        || !ccm_same_expression(*(_DWORD *)(first_assign + 32), *(_DWORD *)(second_assign + 32)) )
      {
LABEL_7:
        qmemcpy(extent_out, extent, 0x20u);
        return extent_out;
      }
      extent[1] = 2;
      first_action = an_merge(first_expression);
      extent[3] = first_action;
      second_action = an_merge(second_expression);
      extent[6] = second_action;
LABEL_39:
      first_action = an_exp(first_action);
      second_action = an_exp(second_action);
      while ( first_action && second_action )
      {
        first_kind = *(_BYTE *)(first_action + 21);
        second_kind = *(_BYTE *)(second_action + 21);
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
                qmemcpy(saved_extent, extent, sizeof(saved_extent));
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
        else if ( ccm_same_expression(*(_DWORD *)(first_action + 24), *(_DWORD *)(second_action + 24)) )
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
        qmemcpy(extent_out, saved_extent, 0x20u);
      else
        qmemcpy(extent_out, extent, 0x20u);
      return extent_out;
  }
}
