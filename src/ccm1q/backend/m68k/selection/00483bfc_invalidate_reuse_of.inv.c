/* Inverse of invalidate_reuse_of (00483bfc), from its code: (opt_37 prints the
   expression through 004712b0, not in the build: -1) every reuse entry, in list order,
   whose expression holds the given one (count_expression_occurrences > 0) is removed
   (reuse_list_remove: unlinked, onto the free list).  So with the lists after: the entries
   left hold it nowhere; the removed ones are the free list's first k (the last removed
   first), each holding it, linked back by its previous pointer (that entry in the list
   then, or the head) — every k whose relinking holds and whose last count call (on the
   list's last entry before; none for an empty list) left count_expression_occurrences'
   globals as they are; the compare flag set when a comparison set it.  *ks the k giving
   the state (ascending), their number; 0 when none, -1 for opt_37. */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct ReuseEntryInvalidate { struct ReuseEntryInvalidate *next, *previous; int unknown_08; const InvNode *expression_0c; } ReuseEntryInvalidate;
extern ReuseEntryInvalidate *reuse_entries_invalidate __asm__("DAT_004bb8a8");
extern ReuseEntryInvalidate *reuse_free_invalidate __asm__("DAT_004bb8a4");
extern char opt_37_invalidate __asm__("DAT_004be677");
extern int same_expression_count_invalidate __asm__("DAT_004b74ec");
extern const InvNode *same_expression_target_invalidate __asm__("DAT_004b74e8");
extern const InvNode *first_same_expression_invalidate __asm__("DAT_004b74e4");
extern int compare_saw_volatile_invalidate __asm__("DAT_004bb8ac");
extern char backend_opcode_class_flags_invalidate[98] __asm__("DAT_004bd5a0");

/* the occurrences of the target in a tree (count_same_expression's walk), the first one */
static int occurrences(const InvNode *node, const InvNode *target, const InvNode **first, int *marks, int depth)
{
  int op, f, n = 0;
  if ( !node || depth > 4096 )
    return 0;
  *marks |= inv_ccm_same_expression_marks(node, target);
  if ( inv_ccm_same_expression_holds(node, 1, target) && (++n, !*first) )
    *first = node;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_invalidate[op];
  if ( f & 0x10 )
    return n;
  n += occurrences((const InvNode *)node->left_1c, target, first, marks, depth + 1);
  if ( !(f & 0x20) )
    n += occurrences((const InvNode *)node->right_20, target, first, marks, depth + 1);
  if ( op == 96 || op == 97 )
    n += occurrences((const InvNode *)node->third_24, target, first, marks, depth + 1);
  return n;
}

#define ENTRIES 4096
static const ReuseEntryInvalidate *list[ENTRIES];

int inv_invalidate_reuse_of(const InvNode *expression, int *ks, int max)
{
  const ReuseEntryInvalidate *entry, *freed;
  const InvNode *first;
  int n = 0, k, count = 0, marks = 0, at;
  if ( opt_37_invalidate )
    return -1;
  for ( entry = reuse_entries_invalidate; entry; entry = entry->next )
  {
    first = 0;
    if ( n == ENTRIES || occurrences(entry->expression_0c, expression, &first, &marks, 0) )
      return 0;
    list[n++] = entry;
  }
  for ( k = 0, freed = reuse_free_invalidate;; ++k, freed = freed->next )
  {
    /* k entries back: the globals of the last count (the list's last entry), the flag */
    {
      int last_count = 0, last_marks = marks;
      const InvNode *last_first = 0;
      if ( n )
        last_count = occurrences(list[n - 1]->expression_0c, expression, &last_first, &last_marks, 0);
      if ( (!n || (same_expression_target_invalidate == expression && same_expression_count_invalidate == last_count && first_same_expression_invalidate == last_first))
           && (!last_marks || compare_saw_volatile_invalidate == 1) && count < max )
        ks[count++] = k;
    }
    /* the next freed entry back: holding the expression, its previous in the list (or the head) */
    if ( !freed || n == ENTRIES )
      break;
    first = 0;
    if ( !occurrences(freed->expression_0c, expression, &first, &marks, 0) )
      break;
    if ( freed->previous )
    {
      for ( at = 0; at < n && list[at] != freed->previous; ++at )
        ;
      if ( at == n )
        break;
      memmove(&list[at + 2], &list[at + 1], sizeof(list[0]) * (unsigned int)(n - at - 1)), list[at + 1] = freed, ++n;
    }
    else
      memmove(&list[1], &list[0], sizeof(list[0]) * (unsigned int)n), list[0] = freed, ++n;
  }
  return count;
}
