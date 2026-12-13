#include "compiler_abi.h"
#include "options_file.h"
extern char str_union[];
extern char str_class_struct[];
extern char str_struct[];
char *__cdecl describe_type_text(unsigned char *aggregate_header);

char *__cdecl describe_type_text(unsigned char *aggregate_header)
{
  if ( (*aggregate_header & 0xF) == 0xC )
    return str_union;
  if ( compiler_options.dialect )
    return str_class_struct;
  return str_struct;
}
