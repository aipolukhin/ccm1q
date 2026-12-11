/* Inverse of reuse_register_matches (00485536), from its code: 1 when the reuse entry of
   the wanted register holds the node's expression (its register's mask not busy,
   ccm_same_expression, DAT_004bb8ac clear after the comparison, the expression root not
   using its register: tree_uses_register_mask); else with the node's register (+0x1c)
   made the wanted one for the time, the same test on the entry of its old register; the
   node is given back as it was.  The node is not changed: the value is read by those tests
   (inv_reuse_register_matches_holds).  The comparisons may set DAT_004bb8ac: then it is
   1 after, its value before read only by a test before such a comparison: *flag_before
   the values before giving the value (bit 0: 0, bit 1: nonzero); *calls the calls made
   (1 the first comparison, 2 its tree test, 4 the second comparison, 8 its tree test:
   tree_uses_register_mask's globals then the last one's, before any).  1 when some flag
   before gives the value, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct ReuseEntry { struct ReuseEntry *next; int unknown_04; short register_id_08, unknown_0a; const InvNode *expression_0c; } ReuseEntry;
extern ReuseEntry *reuse_entries_matches __asm__("DAT_004bb8a8");
extern unsigned int register_masks_matches[24] __asm__("DAT_004bc490");
extern unsigned int busy_register_mask_matches __asm__("DAT_004bdc48");
extern int compare_saw_volatile_matches __asm__("DAT_004bb8ac");
extern InvNode *codegen_expression_root_matches __asm__("DAT_004bdca0");
extern int register_mask_used_matches __asm__("DAT_004b74c4");
extern unsigned int wanted_register_mask_matches __asm__("DAT_004b74c8");

static const ReuseEntry *entry_of(int register_id)
{
  const ReuseEntry *entry;
  for ( entry = reuse_entries_matches; entry; entry = entry->next )
    if ( entry->register_id_08 == register_id )
      return entry;
  return 0;
}

/* one test with the flag before (0 or 1); *marked: a comparison so far set the flag */
static int test(InvNode *node, int register_id, int flag_before, int *marked, int *calls, int bit, int *last_register, int *last_used)
{
  const ReuseEntry *entry = entry_of(register_id);
  if ( !entry || (register_masks_matches[entry->register_id_08] & busy_register_mask_matches) )
    return 0;
  *calls |= bit;
  *marked |= inv_ccm_same_expression_marks(node, entry->expression_0c);
  if ( !inv_ccm_same_expression_holds(node, 1, entry->expression_0c) || (*marked ? 1 : flag_before) )
    return 0;
  *calls |= bit << 1, *last_register = entry->register_id_08;
  *last_used = (inv_tree_uses_register_mask(codegen_expression_root_matches) >> entry->register_id_08) & 1;
  return !*last_used;
}

static int run(InvNode *node, int wanted, int flag_before, int *marked, int *calls, int *last_register, int *last_used)
{
  int old, value;
  *marked = 0, *calls = 0, *last_register = -1;
  if ( test(node, wanted, flag_before, marked, calls, 1, last_register, last_used) )
    return 1;
  old = (int)node->left_1c, node->left_1c = (unsigned int)wanted;
  value = test(node, old, flag_before, marked, calls, 4, last_register, last_used);
  node->left_1c = (unsigned int)old;
  return value;
}

int inv_reuse_register_matches_holds(InvNode *node, int wanted, int value, int *flag_before, int *calls)
{
  int b, marked, last_register, last_used;
  *flag_before = 0;
  for ( b = 0; b < 2; ++b )   /* (the flag is read as zero or not: two cases) */
  {
    if ( run(node, wanted, b, &marked, calls, &last_register, &last_used) != (value != 0) )
      continue;
    if ( marked ? compare_saw_volatile_matches != 1 : (compare_saw_volatile_matches != 0) != b )
      continue;
    if ( last_register >= 0 && (wanted_register_mask_matches != register_masks_matches[last_register] || register_mask_used_matches != last_used) )
      continue;
    *flag_before |= 1 << b;
  }
  return *flag_before != 0;
}
