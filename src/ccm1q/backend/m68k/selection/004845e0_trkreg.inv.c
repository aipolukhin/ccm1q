/* Inverse of trkreg (004845e0), from its code: a duplicate's expression is cloned
   (backend_clone_expression_form, mode 1) from a reset clone_memory_class and
   clone_dependency_mask (the clone gathers them); another sets them to the class and the
   mask given.  The entry is skipped (the value the clone, 0) for a duplicate without a clone,
   (the value the class) for one whose clone has a memory class unless opt_2f, (the value the
   node) for one whose clone is already in the register (find_register_node); else the
   "trkreg" line under opt_37 (dump_expression_node: a trap stub: -1) and an entry allocated
   (reuse_entry_allocate) with the register, the class, the expression (the clone) and the
   mask, pushed on reuse_entries (reuse_list_push), the value its.  So the trace (the clone's
   pre-order record with the masks at its entry, the search, the allocation, the push), the
   entry and the masks after give the arguments; the masks before are overwritten: any
   (inv_trkreg_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_2f_trkreg __asm__("DAT_004be66f");
extern char opt_37_trkreg __asm__("DAT_004be677");
extern char clone_memory_class_trkreg __asm__("DAT_004bc461");
extern int clone_dependency_mask_trkreg __asm__("DAT_004bc45c");
extern void *reuse_entries_trkreg __asm__("DAT_004bb8a8");
int inv_trkreg_member(int tracked_register, unsigned int tracked_expression, int duplicate, char entry_memory_class, int entry_dependency_mask,
                      unsigned int value, const InvDriverCall *calls, int count)
{
  const unsigned char *entry;
  unsigned int expression = tracked_expression;
  int k = 0;
  if ( duplicate )
  {
    if ( count < 1 || calls[0].kind != INV_DRIVER_CLONE || calls[0].a != tracked_expression || calls[0].b != 1 || calls[0].c || calls[0].d )
      return 0;
    expression = calls[0].value, k = 1;
    if ( !expression )
      return count == 1 && !value;
    if ( !opt_2f_trkreg && clone_memory_class_trkreg )
      return count == 1 && value == (unsigned int)(int)clone_memory_class_trkreg;
    if ( count < 2 || calls[1].kind != INV_DRIVER_FIND_REGISTER || calls[1].a != expression || (int)calls[1].b != tracked_register )
      return 0;
    k = 2;
    if ( calls[1].value )
      return count == 2 && value == calls[1].value;
  }
  else if ( clone_memory_class_trkreg != entry_memory_class || clone_dependency_mask_trkreg != entry_dependency_mask )
    return 0;
  if ( opt_37_trkreg )
    return -1;
  if ( count != k + 2 || calls[k].kind != INV_DRIVER_ALLOCATE_ENTRY || calls[k + 1].kind != INV_DRIVER_PUSH_ENTRY
       || calls[k + 1].a != (unsigned int)&reuse_entries_trkreg || calls[k + 1].b != calls[k].value || calls[k + 1].value != value )
    return 0;
  entry = (const unsigned char *)calls[k].value;
  return *(const short *)(entry + 8) == (short)tracked_register && (char)entry[10] == clone_memory_class_trkreg && *(const unsigned int *)(entry + 12) == expression
         && *(const int *)(entry + 16) == clone_dependency_mask_trkreg;
}
