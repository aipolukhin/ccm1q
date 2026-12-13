/* Rebind pending increments when a use is moved to another item. */
#include "compiler_abi.h"
#include "options_file.h"
#include "address_increments.h"

extern int lib_printf(const char *const format, ...);
extern char str_adjust_ppnodes_begin[];
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset);
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern int __cdecl item_tree(int item);
extern int __cdecl find_single_occurrence(SdsExpression *node, int expression);
extern char str_adjusting_old[];
extern int __cdecl print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char str_to_new[];
extern char adjust_ppnodes_trace_end[];
extern char str_adjust_ppnodes_done[];
int __cdecl adjust_ppnodes(SdsSourceStatement *old_item, SdsSourceStatement *new_item);

int __cdecl adjust_ppnodes(SdsSourceStatement *old_item, SdsSourceStatement *new_item)
{
  if (compiler_options.dump_function_passes)
    lib_printf(str_adjust_ppnodes_begin);
  for (SdsPendingAddressIncrement *pending = reset_counter_once(0); pending; pending = pending->next)
  {
    if (pending->use_item != old_item)
      continue;
    pending->use_item = new_item;
    pending->use = find_rewrite_use(new_item, pending->owner, 0);
    SdsExpression *old_indirection = pending->indirection;
    SdsExpression *new_tree = (SdsExpression *)item_tree((int)new_item);
    pending->indirection = (SdsExpression *)find_single_occurrence(new_tree, (int)old_indirection);
    if (compiler_options.dump_function_passes)
    {
      lib_printf(str_adjusting_old);
      print_hex_word(&debug_output_file, (int)old_item);
      lib_printf(str_to_new);
      print_hex_word(&debug_output_file, (int)new_item);
      lib_printf(adjust_ppnodes_trace_end);
    }
  }
  if (compiler_options.dump_function_passes)
    return lib_printf(str_adjust_ppnodes_done);
  return 0;
}
