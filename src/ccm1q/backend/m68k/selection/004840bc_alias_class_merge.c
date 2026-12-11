/* 004840bc alias_class_merge (READ: the merged alias class of two classes (0, the alias classes, chkalias, else DAT_004bc454)) */
#include "ccm1q_raw.h"
extern unsigned int shift_count_type_class __asm__("DAT_004bc458");
extern unsigned int char_type_class __asm__("DAT_004bc454");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
int __cdecl alias_class_merge(int first_class, int second_class) __asm__("FUN_004840bc");

int __cdecl alias_class_merge(int first_class, int second_class)
{
  if ( !first_class )
    return second_class;
  if ( first_class == shift_count_type_class || first_class == char_type_class || first_class == 19 )
    return first_class;
  if ( second_class == shift_count_type_class || second_class == char_type_class || second_class == 19 )
    return second_class;
  if ( chkalias(first_class, second_class) )
    return first_class;
  return char_type_class;
}
