/* 00470029 register_class_conversion (READ: register_class_fits/crunch (ASSIGN): -1/0/1 for a move between two type classes (floats by DAT_004ac044)) */
#include "ccm1q_raw.h"
extern char float_rules_flag __asm__("DAT_004ac044");
int __cdecl register_class_conversion(int first_type_class, int second_type_class, int ignored_register_id) __asm__("FUN_00470029");

int __cdecl register_class_conversion(int first_type_class, int second_type_class, int ignored_register_id)
{
  int result; // eax
  int first_is_float; // [esp+10h] [ebp-8h]
  int second_is_float; // [esp+14h] [ebp-4h]

  first_is_float = 0;
  second_is_float = 0;
  if ( first_type_class == 8 || first_type_class == 9 )
    first_is_float = 1;
  if ( second_type_class == 8 || second_type_class == 9 )
    second_is_float = 1;
  if ( first_is_float || second_is_float )
  {
    if ( float_rules_flag )
      return !first_is_float || !second_is_float;
    else
      return second_type_class != first_type_class;
  }
  else
  {
    switch ( second_type_class )
    {
      case 2:
      case 3:
        if ( first_type_class < 13 || first_type_class > 18 )
          goto LABEL_36;
        result = 1;
        break;
      case 4:
      case 5:
      case 10:
      case 20:
        if ( first_type_class < 13 || first_type_class > 18 )
        {
          if ( first_type_class != 3 )
            goto LABEL_36;
          result = -1;
        }
        else
        {
          result = 1;
        }
        break;
      case 6:
      case 7:
      case 11:
      case 21:
        if ( first_type_class < 13 || first_type_class > 18 )
        {
          if ( first_type_class != 3 && first_type_class != 5 && first_type_class != 10 && first_type_class != 20 )
            goto LABEL_36;
          result = -1;
        }
        else
        {
          result = 1;
        }
        break;
      default:
LABEL_36:
        result = 0;
        break;
    }
  }
  return result;
}
