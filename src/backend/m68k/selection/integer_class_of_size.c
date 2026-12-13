#include "compiler_abi.h"
extern short char_type_width;
extern short short_type_width;
extern short int_type_width;
extern short long_type_width;
int __cdecl integer_class_of_size(int object_size);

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
