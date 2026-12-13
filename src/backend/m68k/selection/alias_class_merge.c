#include "compiler_abi.h"
extern unsigned int shift_count_type_class;
extern unsigned int char_type_class;
extern int chkalias(int, int);
int alias_class_merge(int first_class, int second_class)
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
