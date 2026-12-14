#include "compiler_abi.h"
#include "type_queries.h"
#include "options_file.h"

extern char str_union[];
extern char str_class_struct[];
extern char str_struct[];
const char *describe_type_text(const SdsTypeHeader *type)
{
  if ( (type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_UNION )
    return str_union;
  if ( compiler_options.dialect )
    return str_class_struct;
  return str_struct;
}
