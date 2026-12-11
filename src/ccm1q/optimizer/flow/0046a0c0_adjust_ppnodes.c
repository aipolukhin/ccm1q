/* 0046a0c0. Rebind pending increments when a use is moved to another item. */
#include "ccm1q_raw.h"
#include "address_increments.h"

extern int lib_printf(const char *const format, ...) __asm__("FID_conflict:_wprintf");
extern char str_adjust_ppnodes_begin[] __asm__("s_adjust_ppnodes_-_begin_004ac948");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset) __asm__("FUN_00468dc0");
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern int __cdecl item_tree(int item) __asm__("FUN_004452d4");
extern int __cdecl find_single_occurrence(SdsNodeCandidate *node, int expression) __asm__("FUN_00420bbd");
extern char str_adjusting_old[] __asm__("s_adjusting_old:_004ac960");
extern int __cdecl print_hex_word(FILE *stream, int word) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_to_new[] __asm__("s_to_new:_004ac970");
extern char ccm1q_ref_004ac97c[] __asm__("DAT_004ac97c");
extern char str_adjust_ppnodes_done[] __asm__("s_adjust_ppnodes_-_done_004ac980");
int __cdecl adjust_ppnodes(SdsSourceStatementCandidate *old_item, SdsSourceStatementCandidate *new_item) __asm__("FUN_0046a0c0");

int __cdecl adjust_ppnodes(SdsSourceStatementCandidate *old_item, SdsSourceStatementCandidate *new_item)
{
  if (opt_5b_function_dump)
    lib_printf(str_adjust_ppnodes_begin);
  for (SdsPendingAddressIncrement *pending = reset_counter_once(0); pending; pending = pending->next)
  {
    if (pending->use_item != old_item)
      continue;
    pending->use_item = new_item;
    pending->use = find_rewrite_use(new_item, pending->owner, 0);
    SdsNodeCandidate *old_indirection = pending->indirection;
    SdsNodeCandidate *new_tree = (SdsNodeCandidate *)item_tree((int)new_item);
    pending->indirection = (SdsNodeCandidate *)find_single_occurrence(new_tree, (int)old_indirection);
    if (opt_5b_function_dump)
    {
      lib_printf(str_adjusting_old);
      print_hex_word(&debug_output_file, (int)old_item);
      lib_printf(str_to_new);
      print_hex_word(&debug_output_file, (int)new_item);
      lib_printf(ccm1q_ref_004ac97c);
    }
  }
  if (opt_5b_function_dump)
    return lib_printf(str_adjust_ppnodes_done);
  return 0;
}
