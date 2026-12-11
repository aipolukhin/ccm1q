/* 00483ea9 chkalias (BINARY_PREFIX: strings chkalias - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_chkalias_tcb[] __asm__("s_chkalias_-_tcb_004b4a00");
extern unsigned int shift_count_type_class __asm__("DAT_004bc458");
extern unsigned int char_type_class __asm__("DAT_004bc454");
extern char str_chkalias[] __asm__("s_chkalias_004b4a10");
int __cdecl chkalias(int first_class, int second_class) __asm__("FUN_00483ea9");

int __cdecl chkalias(int first_class, int second_class)
{
  int result; // eax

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
        goto LABEL_40;
      result = 1;
      break;
    case 4:
    case 5:
      if ( second_class != 5 && second_class != 4 )
        goto LABEL_40;
      result = 1;
      break;
    case 6:
    case 7:
      if ( second_class != 7 && second_class != 6 )
        goto LABEL_40;
      result = 1;
      break;
    case 13:
    case 16:
      if ( second_class != 16 && second_class != 13 )
        goto LABEL_40;
      result = 1;
      break;
    case 14:
    case 17:
      if ( second_class != 17 && second_class != 14 )
        goto LABEL_40;
      result = 1;
      break;
    case 15:
    case 18:
      if ( second_class != 18 && second_class != 15 )
        goto LABEL_40;
      result = 1;
      break;
    default:
      ccm_template_error(str_chkalias);
LABEL_40:
      result = 0;
      break;
  }
  return result;
}
