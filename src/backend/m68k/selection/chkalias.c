#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_chkalias_tcb[];
extern unsigned int shift_count_type_class;
extern unsigned int char_type_class;
extern char str_chkalias[];
int __cdecl chkalias(int first_class, int second_class);

int __cdecl chkalias(int first_class, int second_class)
{
  int result;

  if ( second_class < 1 || second_class > 21 && second_class != 31 )
    ccm_template_error(str_chkalias_tcb);
  if ( first_class == shift_count_type_class || first_class == char_type_class || first_class == 19 )
    return 1;
  if ( second_class == shift_count_type_class || second_class == char_type_class || second_class == 19 )
    return 1;
  switch ( first_class )
  {
    case 1:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 20:
    case 21:
    case 31:
      if ( second_class != first_class )
        goto reject_alias_pair;
      result = 1;
      break;
    case 4:
    case 5:
      if ( second_class != 5 && second_class != 4 )
        goto reject_alias_pair;
      result = 1;
      break;
    case 6:
    case 7:
      if ( second_class != 7 && second_class != 6 )
        goto reject_alias_pair;
      result = 1;
      break;
    case 13:
    case 16:
      if ( second_class != 16 && second_class != 13 )
        goto reject_alias_pair;
      result = 1;
      break;
    case 14:
    case 17:
      if ( second_class != 17 && second_class != 14 )
        goto reject_alias_pair;
      result = 1;
      break;
    case 15:
    case 18:
      if ( second_class != 18 && second_class != 15 )
        goto reject_alias_pair;
      result = 1;
      break;
    default:
      ccm_template_error(str_chkalias);
reject_alias_pair:
      result = 0;
      break;
  }
  return result;
}
