/* 00486c62 integer_class_of_size (READ: the backend integer class (2 char, 3 short, 4 int, 5 long) of a byte size from the type widths, 0 for none) */
#include "ccm1q_raw.h"
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern __int16 short_type_width __asm__("DAT_004bdb86");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern __int16 long_type_width __asm__("DAT_004bdb8a");
int __cdecl integer_class_of_size(int object_size) __asm__("FUN_00486c62");

int __cdecl integer_class_of_size(int object_size)
{
  if ( char_type_width == object_size )
    return 2;
  if ( short_type_width == object_size )
    return 3;
  if ( int_type_width == object_size )
    return 4;
  if ( long_type_width == object_size )
    return 5;
  return 0;
}
