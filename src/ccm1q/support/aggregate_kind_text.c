#include "compiler_abi.h"
#include "options_file.h"
extern const char str_union_2[];
extern const char str_class_struct_2[];
extern const char str_struct_2[];
const char *__cdecl aggregate_kind_text(int allocation_mode);

const char *__cdecl aggregate_kind_text(int allocation_mode)
{
  if ( allocation_mode == 6 )
    return str_union_2;
  if ( compiler_options.dialect )
    return str_class_struct_2;
  return str_struct_2;
}
