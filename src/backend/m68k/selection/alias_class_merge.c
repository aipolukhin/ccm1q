#include "compiler_abi.h"
#include "instruction_rules.h"

extern unsigned int shift_count_type_class;
extern unsigned int char_type_class;
int chkalias(int, int);
int alias_class_merge(int first_class, int second_class)
{
  if ( !first_class )
    return second_class;
  if ( first_class == shift_count_type_class || first_class == char_type_class || first_class == M68K_TYPE_CLASS_AGGREGATE_OR_MEMBER_POINTER )
    return first_class;
  if ( second_class == shift_count_type_class || second_class == char_type_class || second_class == M68K_TYPE_CLASS_AGGREGATE_OR_MEMBER_POINTER )
    return second_class;
  if ( chkalias(first_class, second_class) )
    return first_class;
  return char_type_class;
}
