/* Inverse of invalidate_memory_class (00483dc7), from its code: every reuse entry with a memory class, when opt_2a also aliasing the written class (chkalias), is removed.
   The entries it removes go to the free list in list order (reuse_list_remove), each
   keeping its previous link; with opt_37 notes are printed (not inverted). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void **reuse_entries_00483dc7 __asm__("DAT_004bb8a8");
extern void **reuse_free_00483dc7 __asm__("DAT_004bb8a4");
extern char opt_2a_invalidate __asm__("DAT_004be66a");
extern int __cdecl chkalias_invalidate(int first_class, int second_class) __asm__("FUN_00483ea9");
static int removed(void **entry, int write_type_class)
{
  int memory_class = ((signed char *)entry)[10];
  return memory_class && (!opt_2a_invalidate || chkalias_invalidate(write_type_class, memory_class));
}

/* the removals undone (inv_reuse_list_remove, last removed first): the free list's first
   entries, each one the predicate removes; the survivors none it removes.  Every k from 0
   to that count is a preimage (the older free entries were free before): the count, or -1
   when a survivor is one it removes. */

int inv_invalidate_memory_class(int write_type_class)
{
  void **e;
  int k = 0;
  for ( e = reuse_entries_00483dc7; e; e = (void **)e[0] )
    if ( removed(e, write_type_class) )
      return -1;
  for ( e = reuse_free_00483dc7; e && removed(e, write_type_class); e = (void **)e[0] )
    ++k;
  return k;
}

/* the lists before for k removals */
void inv_invalidate_memory_class_apply(int k)
{
  while ( k-- > 0 )
    inv_reuse_list_remove((void **)&reuse_entries_00483dc7, (void **)reuse_free_00483dc7);
}
