#include "compiler_abi.h"
extern int ccm1q_index_chunks;
extern unsigned int statement_count;
extern int __cdecl ccm_template_error(char *Source);
extern char str_avail_asn_no_ran[];
extern char str_avail_asn[];
long long __cdecl avail_asn(void *selection_bitmap, int reset_event_flags);

long long __cdecl avail_asn(void *selection_bitmap, int reset_event_flags)
{
  int bit;
  unsigned int bits;
  int words;
  int word_position;
  int in_run;
  int chunk_count;
  unsigned int *last_chunk;
  unsigned int *chunk;
  unsigned int statements_left;
  signed int minimum;
  int chunk_used;
  int last_index;
  unsigned int *next_chunk;
  unsigned int or_flags;

  or_flags = 0;
  minimum = 0;
  in_run = 0;
  next_chunk = (unsigned int *)ccm1q_index_chunks;
  chunk_used = 0;
  chunk_count = 0;
  statements_left = statement_count;
  while ( statements_left && selection_bitmap )
  {
    words = *((unsigned int *)selection_bitmap + 1);
    for ( word_position = 0; statements_left && words > word_position; ++word_position )
    {
      bits = *((unsigned int *)selection_bitmap + word_position + 2);
      for ( bit = 0; statements_left && bit < 32; ++bit )
      {
        if ( chunk_used == chunk_count )
        {
          if ( !next_chunk )
            ccm_template_error(str_avail_asn_no_ran);
          chunk = next_chunk;
          next_chunk = (unsigned int *)*next_chunk;
          chunk_count = *((unsigned short *)chunk + 2);
          chunk_used = 0;
        }
        if ( reset_event_flags )
          *((unsigned char *)chunk + chunk_used + 6) = 0;
        if ( (bits & 1) != 0 )
        {
          if ( in_run )
            *((unsigned char *)chunk + chunk_used + 6) |= 1u;
          else
            *((unsigned char *)chunk + chunk_used + 6) |= 3u;
          or_flags |= chunk[2 * chunk_used + 31];
          if ( (signed int)chunk[2 * chunk_used + 30] < (signed int)minimum )
            minimum = chunk[2 * chunk_used + 30];
          last_chunk = chunk;
          last_index = chunk_used;
          in_run = 1;
        }
        else
        {
          if ( in_run )
            *((unsigned char *)last_chunk + last_index + 6) |= 4u;
          in_run = 0;
        }
        ++chunk_used;
        --statements_left;
        bits >>= 1;
      }
    }
    selection_bitmap = *(void **)selection_bitmap;
  }
  if ( in_run )
    *((unsigned char *)last_chunk + last_index + 6) |= 4u;
  if ( !or_flags )
    ccm_template_error(str_avail_asn);
  return CCM1Q_JOIN_U32(or_flags, minimum);
}
