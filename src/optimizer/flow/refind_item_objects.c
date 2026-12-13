#include "compiler_abi.h"
#include "options_file.h"
extern void *current_use_context;
extern unsigned int __cdecl clear_use_list(void *);
extern int __cdecl rfind_objects(SdsExpression *type_header, int, int, SdsExpression *, int, int);
extern void __cdecl dump_indexed_action_details(const SdsSourceStatement *);
int __cdecl refind_item_objects(void *item_handle, SdsExpression *objects_tree);

int __cdecl refind_item_objects(void *item_handle, SdsExpression *objects_tree)
{
  int size_sum;

  current_use_context = item_handle;
  clear_use_list(item_handle);
  size_sum = rfind_objects(objects_tree, 4, 4, 0, 4, 4);
  if ( compiler_options.dump_function_passes )
    dump_indexed_action_details(item_handle);
  return size_sum;
}
