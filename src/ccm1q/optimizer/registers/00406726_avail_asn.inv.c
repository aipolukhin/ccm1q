/* Inverse of avail_asn (00406726), from its code: for each statement (statement_count) its
   bit in the selection walked with the index entries (chunks; none left: the template
   error): with reset_event_flags the entry's event byte (+6 + i) cleared; a selected one
   ORs 3 (a run's first) or 1 into it, its flags into the result's high word, its minimum
   (signed, from 0) into the low one; a run's end ORs 4 into its last one; no flags: the
   template error.  So for the selection the result is read by it, and the event bytes
   before: with reset any; else the after's with the bits the call ORs any (the bytes
   after holding them).  1 when the result and bytes are the call's, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *index_chunks_avail __asm__("DAT_004bd668");
extern unsigned int statement_count_avail __asm__("DAT_004bd648");

/* a selected statement's byte: its marks (3 a run's first, else 1; 4 a run's last) */
static int marked(const unsigned char *event, unsigned int want, int reset)
{
  return reset ? *event == want : (*event & want) == want;
}

/* (ignore: flag bits ORed into the entries after: a caller's register mask) */
int inv_avail_asn_masked(const unsigned int *selection, int reset_event_flags, int minimum, unsigned int flags, unsigned int ignore)
{
  const unsigned int *bitmap = selection;
  unsigned char *chunk = index_chunks_avail, *current = 0, *previous = 0;
  unsigned int left = statement_count_avail, k, used = 0, count = 0, or_flags = 0, previous_marks = 0;
  int low = 0, in_run = 0;
  while ( left && bitmap )
  {
    for ( k = 0; left && k < bitmap[1]; ++k )
    {
      unsigned int bits = bitmap[2 + k], j;
      for ( j = 0; left && j < 32; ++j, bits >>= 1, --left )
      {
        unsigned char *event;
        if ( used == count )
        {
          if ( !chunk )
            return 0;
          current = chunk, chunk = *(unsigned char **)chunk, count = *(unsigned short *)(current + 4), used = 0;
        }
        event = current + 6 + used;
        if ( bits & 1 )
        {
          int *entry = (int *)(current + 120 + 8 * used);
          if ( in_run && !marked(previous, previous_marks, reset_event_flags) )
            return 0;   /* (the one before in the run: not its last) */
          or_flags |= (unsigned int)entry[1] & ~ignore;
          if ( entry[0] < low )
            low = entry[0];
          previous = event, previous_marks = in_run ? 1 : 3, in_run = 1;
        }
        else
        {
          if ( in_run && !marked(previous, previous_marks | 4, reset_event_flags) )
            return 0;
          if ( reset_event_flags && *event )
            return 0;
          in_run = 0;
        }
        ++used;
      }
    }
    bitmap = (const unsigned int *)bitmap[0];
  }
  if ( in_run && !marked(previous, previous_marks | 4, reset_event_flags) )
    return 0;
  return or_flags && or_flags == flags && low == minimum;
}

int inv_avail_asn(const unsigned int *selection, int reset_event_flags, int minimum, unsigned int flags)
{
  return inv_avail_asn_masked(selection, reset_event_flags, minimum, flags, 0);
}

/* the minimum and flags a selection reads (its entries, the ignored bits out): 1, or 0
   past the chunks */
int inv_avail_asn_read(const unsigned int *selection, unsigned int ignore, int *minimum, unsigned int *flags)
{
  const unsigned char *chunk = index_chunks_avail, *current = 0;
  unsigned int left = statement_count_avail, k, used = 0, count = 0;
  *minimum = 0, *flags = 0;
  for ( ; left && selection; selection = (const unsigned int *)selection[0] )
    for ( k = 0; left && k < selection[1]; ++k )
    {
      unsigned int bits = selection[2 + k], j;
      for ( j = 0; left && j < 32; ++j, bits >>= 1, --left, ++used )
      {
        if ( used == count )
        {
          if ( !chunk )
            return 0;
          current = chunk, chunk = *(const unsigned char *const *)chunk, count = *(const unsigned short *)(current + 4), used = 0;
        }
        if ( bits & 1 )
        {
          const int *entry = (const int *)(current + 120 + 8 * used);
          *flags |= (unsigned int)entry[1] & ~ignore;
          if ( entry[0] < *minimum )
            *minimum = entry[0];
        }
      }
    }
  return 1;
}
