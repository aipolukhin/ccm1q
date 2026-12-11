/* 0041b404 build_keyword_buckets (READ: the 16 keyword_buckets of keyword_table's entries taken by their flags (1 always, 2 with the mode 0, 4 under opt_50), chained by string_hash16 of the name) */
#include "ccm1q_raw.h"
extern int keyword_buckets[16] __asm__("DAT_004b73e8");
extern char *keyword_table __asm__("PTR_DAT_004a3ac8");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl string_hash16(_BYTE *) __asm__("FUN_0041b502");
char **__cdecl build_keyword_buckets(int mode) __asm__("FUN_0041b404");

char **__cdecl build_keyword_buckets(int mode)
{
  char **result; // eax
  int bucket; // eax
  char **entry; // [esp+Ch] [ebp-Ch]
  int i; // [esp+10h] [ebp-8h]
  BOOL take; // [esp+14h] [ebp-4h]

  for ( i = 0; i < 16; ++i )
    keyword_buckets[i] = 0;
  for ( entry = &keyword_table; ; entry += 3 )
  {
    result = entry;
    if ( !*entry )
      break;
    take = (*((_WORD *)entry + 3) & 1) != 0;
    if ( (*((_WORD *)entry + 3) & 2) != 0 && !mode )
      take = 1;
    if ( (*((_WORD *)entry + 3) & 4) != 0 && opt_50_dialect )
      take = 1;
    if ( take )
    {
      bucket = string_hash16(*entry);
      entry[2] = (char *)keyword_buckets[bucket];
      keyword_buckets[bucket] = (int)entry;
    }
  }
  return result;
}
