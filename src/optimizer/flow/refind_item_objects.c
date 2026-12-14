#include "compiler_abi.h"
#include "object_uses.h"
#include "options_file.h"

int rfind_objects(SdsExpression *type_header, int, int, SdsExpression *, int, int);
void dump_indexed_action_details(const SdsSourceStatement *);
int refind_item_objects(SdsSourceStatement *statement, SdsExpression *expression)
{
  int size_sum;

  current_use_context = statement;
  clear_use_list(statement);
  size_sum = rfind_objects(expression, 4, 4, 0, 4, 4);
  if ( compiler_options.dump_function_passes )
    dump_indexed_action_details(statement);
  return size_sum;
}
