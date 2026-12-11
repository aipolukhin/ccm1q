/* Inverse of mark_register_lives (0040696f), from its code: over the index chunks
   (DAT_004bd668: per event a flag byte +6 and an entry +0x78: minimum, flags), each event
   flagged 1 gets the register's mask (register_masks) in its flags; with a variable, an
   event flagged 2 starts a life in the register there and one flagged 4 a dead life at
   the next event (add_location_life).  So the chunks after give: the flags before without
   the mask where flagged 1 (*free: the mask); the register: with a variable the value of
   its start records (the records read along the events: each start a record of kind 1
   with that value or one rewritten at that event; *register_id), else any whose mask is
   in every flagged entry's flags (registers[]: their number).  The number of registers,
   -1 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *index_chunks_lives __asm__("DAT_004bd668");
extern unsigned int register_masks_lives[24] __asm__("DAT_004bc490");

/* the events flagged 1 (their flags ANDed, their highest minimum), and, with a variable,
   its start records' value at the events flagged 2 (*starts: 0 none, 1 one value, 2 two
   values) */
int inv_mark_register_lives_scan(const unsigned char *variable, int kind, unsigned int *and_flags, int *minimum_high, int *value, int *starts)
{
  const unsigned char *chunk;
  const unsigned int *record = variable ? *(const unsigned int *const *)variable : 0;
  unsigned int base = 0, j;
  *and_flags = 0xffffffffu, *minimum_high = (int)0x80000000, *value = 0, *starts = 0;
  for ( chunk = index_chunks_lives; chunk; base += *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk )
    for ( j = 0; j < *(const unsigned short *)(chunk + 4); ++j )
    {
      unsigned char flags = chunk[6 + j];
      const int *entry = (const int *)(chunk + 120 + 8 * j);
      if ( flags & 1 )
      {
        *and_flags &= (unsigned int)entry[1];
        if ( entry[0] > *minimum_high )
          *minimum_high = entry[0];
      }
      if ( variable && (flags & 2) )
      {
        /* the record at this event (records by rising events) */
        while ( record && ((const unsigned char *)record)[20] == 81 && record[11] < base + j )
          record = (const unsigned int *)record[0];
        if ( !record || ((const unsigned char *)record)[20] != 81 || record[11] != base + j || (int)(record[1] >> 28 & 7) != kind )
          return -1;
        {
          int got = (int)(record[1] & 0xfffffff);
          if ( got & 0x8000000 )
            got |= (int)0xf0000000;
          if ( !*starts )
            *value = got, *starts = 1;
          else if ( *value != got )
            *starts = 2;
        }
      }
    }
  return 0;
}

int inv_mark_register_lives(const unsigned char *variable, int *registers, int max, unsigned int *free_bits)
{
  unsigned int and_flags;
  int high, value, starts, r, n = 0;
  if ( inv_mark_register_lives_scan(variable, 1, &and_flags, &high, &value, &starts) < 0 || starts == 2 )
    return -1;
  for ( r = 0; r < 24; ++r )
    if ( (register_masks_lives[r] & and_flags) == register_masks_lives[r] && register_masks_lives[r] && (!starts || r == value) && n < max )
      registers[n++] = r;
  *free_bits = n == 1 ? register_masks_lives[registers[0]] : 0;
  return n;
}
