/* 00406726 avail_asn (BINARY_PREFIX: strings avail_asn - ...) */
#include "ccm1q_raw.h"
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_avail_asn_no_ran[] __asm__("s_avail_asn_-_no_ran_004a1714");
extern char str_avail_asn[] __asm__("s_avail_asn_004a1728");
__int64 __cdecl avail_asn(void *selection_bitmap, int reset_event_flags) __asm__("FUN_00406726");

__int64 __cdecl avail_asn(void *selection_bitmap, int reset_event_flags)
{
  int bit; // [esp+10h] [ebp-48h]
  unsigned int bits; // [esp+14h] [ebp-44h]
  int words; // [esp+18h] [ebp-40h]
  int word_position; // [esp+1Ch] [ebp-3Ch]
  int in_run; // [esp+24h] [ebp-34h]
  int chunk_count; // [esp+28h] [ebp-30h]
  _DWORD *last_chunk; // [esp+2Ch] [ebp-2Ch]
  _DWORD *chunk; // [esp+30h] [ebp-28h]
  unsigned int statements_left; // [esp+34h] [ebp-24h]
  signed int minimum; // [esp+38h] [ebp-20h]
  int chunk_used; // [esp+3Ch] [ebp-1Ch]
  int last_index; // [esp+40h] [ebp-18h]
  _DWORD *next_chunk; // [esp+4Ch] [ebp-Ch]
  unsigned int or_flags; // [esp+54h] [ebp-4h]

  or_flags = 0;
  minimum = 0;
  in_run = 0;
  next_chunk = (_DWORD *)ccm1q_index_chunks;
  chunk_used = 0;
  chunk_count = 0;
  statements_left = statement_count;
  while ( statements_left && selection_bitmap )
  {
    words = *((_DWORD *)selection_bitmap + 1);
    for ( word_position = 0; statements_left && words > word_position; ++word_position )
    {
      bits = *((_DWORD *)selection_bitmap + word_position + 2);
      for ( bit = 0; statements_left && bit < 32; ++bit )
      {
        if ( chunk_used == chunk_count )
        {
          if ( !next_chunk )
            ccm_template_error(str_avail_asn_no_ran);
          chunk = next_chunk;
          next_chunk = (_DWORD *)*next_chunk;
          chunk_count = *((unsigned __int16 *)chunk + 2);
          chunk_used = 0;
        }
        if ( reset_event_flags )
          *((_BYTE *)chunk + chunk_used + 6) = 0;
        if ( (bits & 1) != 0 )
        {
          if ( in_run )
            *((_BYTE *)chunk + chunk_used + 6) |= 1u;
          else
            *((_BYTE *)chunk + chunk_used + 6) |= 3u;
          or_flags |= chunk[2 * chunk_used + 31];
          if ( (signed __int32)chunk[2 * chunk_used + 30] < (signed __int32)minimum )
            minimum = chunk[2 * chunk_used + 30];
          last_chunk = chunk;
          last_index = chunk_used;
          in_run = 1;
        }
        else
        {
          if ( in_run )
            *((_BYTE *)last_chunk + last_index + 6) |= 4u;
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
    *((_BYTE *)last_chunk + last_index + 6) |= 4u;
  if ( !or_flags )
    ccm_template_error(str_avail_asn);
  return __PAIR64__(or_flags, minimum);
}
