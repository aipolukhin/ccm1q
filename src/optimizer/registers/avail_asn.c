#include "compiler_abi.h"
#include "statement_allocation.h"

extern unsigned int statement_count;
int ccm_template_error(char *Source);
extern char str_avail_asn_no_ran[];
extern char str_avail_asn[];
long long avail_asn(void *selection_bitmap, int reset_event_flags)
{
  int bit;
  unsigned int bits;
  int words;
  int word_position;
  int in_run;
  int chunk_count;
  SdsStatementAllocationChunk *last_chunk;
  SdsStatementAllocationChunk *chunk;
  unsigned int statements_left;
  signed int minimum;
  int chunk_used;
  int last_index;
  SdsStatementAllocationChunk *next_chunk;
  const SdsBitmapChunk *selection = selection_bitmap;
  unsigned int or_flags;

  or_flags = 0;
  minimum = 0;
  in_run = 0;
  next_chunk = statement_allocation_chunks;
  chunk_used = 0;
  chunk_count = 0;
  statements_left = statement_count;
  while ( statements_left && selection )
  {
    words = selection->word_count;
    const unsigned int *selection_words = &selection->first_word;
    for ( word_position = 0; statements_left && words > word_position; ++word_position )
    {
      bits = selection_words[word_position];
      for ( bit = 0; statements_left && bit < 32; ++bit )
      {
        if ( chunk_used == chunk_count )
        {
          if ( !next_chunk )
            ccm_template_error(str_avail_asn_no_ran);
          chunk = next_chunk;
          next_chunk = next_chunk->next;
          chunk_count = chunk->count;
          chunk_used = 0;
        }
        if ( reset_event_flags )
          chunk->lifetime_marks[chunk_used] = 0;
        if ( (bits & 1) != 0 )
        {
          if ( in_run )
            chunk->lifetime_marks[chunk_used] |= STATEMENT_IN_LIVE_RANGE;
          else
            chunk->lifetime_marks[chunk_used] |= STATEMENT_IN_LIVE_RANGE | STATEMENT_STARTS_LIVE_RANGE;
          or_flags |= chunk->entries[chunk_used].registers;
          if ( chunk->entries[chunk_used].frame_offset < minimum )
            minimum = chunk->entries[chunk_used].frame_offset;
          last_chunk = chunk;
          last_index = chunk_used;
          in_run = 1;
        }
        else
        {
          if ( in_run )
            last_chunk->lifetime_marks[last_index] |= STATEMENT_ENDS_LIVE_RANGE;
          in_run = 0;
        }
        ++chunk_used;
        --statements_left;
        bits >>= 1;
      }
    }
    selection = selection->next;
  }
  if ( in_run )
    last_chunk->lifetime_marks[last_index] |= STATEMENT_ENDS_LIVE_RANGE;
  if ( !or_flags )
    ccm_template_error(str_avail_asn);
  return pack_statement_allocation(minimum, or_flags);
}
