/* Inverse of run_table_cost (00479800), from its code: both sums cleared,
   choose_narrow_shift of the operand (its second record) adding its costs and giving its
   row and shift; the second sum the row's +0x3c and the entries (+0x3c) times +0x14, the
   first the entries times +0x18 halved; then along the table (the chunk iterators) each run
   of neighbours stepping by 1 << shift with the same target: one of three or more takes
   back +0x14 from the second sum and adds +0x18 to a saving for each entry inside it, and
   one more for its first entry when that continues the previous run's keys (key >> shift
   one past it), the next key the run's last plus one; a shorter one only moves that key on;
   the first sum less half the saving.  So the sums before are lost (any); the trace (the
   chooser's pre-order record) and the table walked by the iterators (forward accessors)
   give the sums after (inv_run_table_cost_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *__cdecl make_chunk_iterator_run(unsigned int *iterator, const unsigned int *owner, unsigned int index) __asm__("FUN_0047a241");
extern unsigned int *__cdecl next_chunk_iterator_run(unsigned int *next, const unsigned int *iterator) __asm__("FUN_0047a0e0");
extern int __cdecl chunk_entry_first_run(const unsigned int *iterator) __asm__("FUN_0047a201");
extern int __cdecl chunk_entry_second_run(const unsigned int *iterator) __asm__("FUN_0047a221");
int inv_run_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum,
                             const InvDriverCall *calls, int count)
{
  const unsigned int *row;
  unsigned int current[4], next[4], saved[4], second, first, saving = 0;
  int shift, expected_key = 0;
  if ( count != 1 || calls[0].kind != INV_DRIVER_CHOOSE_NARROW || calls[0].a != (unsigned int)operand || !(calls[0].e & 1) )
    return 0;
  row = (const unsigned int *)calls[0].b, shift = (int)calls[0].value;
  second = calls[0].d + row[15] + table[15] * row[5];
  first = calls[0].c + (table[15] * row[6] >> 1);
  if ( table[15] )
  {
    memcpy(current, make_chunk_iterator_run(current, table, 0), sizeof(current));
    while ( table[15] - 1 > current[0] )
    {
      memcpy(saved, current, sizeof(saved));
      while ( table[15] - 1 > current[0] )
      {
        memcpy(next, next_chunk_iterator_run(next, current), sizeof(next));
        if ( chunk_entry_first_run(next) - chunk_entry_first_run(current) != 1 << shift || chunk_entry_second_run(current) != chunk_entry_second_run(next) )
          break;
        memcpy(current, next, sizeof(current));
      }
      if ( current[0] - saved[0] + 1 <= 2 )
      {
        memcpy(current, saved, sizeof(current));
        if ( (unsigned int)chunk_entry_first_run(current) >> shift == (unsigned int)expected_key )
          ++expected_key;
      }
      else
      {
        second -= row[5] * (current[0] - saved[0] - 1), saving += row[6] * (current[0] - saved[0] - 1);
        if ( (unsigned int)chunk_entry_first_run(saved) >> shift == (unsigned int)expected_key )
          second -= row[5], saving += row[6];
        expected_key = (int)(((unsigned int)chunk_entry_first_run(current) >> shift) + 1);
      }
      memcpy(current, next_chunk_iterator_run(next, current), sizeof(current));
    }
    first -= saving >> 1;
  }
  return second_sum == second && first_sum == first;
}
