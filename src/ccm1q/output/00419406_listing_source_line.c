/* 00419406 listing_source_line (READ: with the listing flag DAT_004a3a50 and an output file a source line (offset DAT_004a3a44, -1 kept) past DAT_004a3a48 added as a listing line (add_listing_line)) */
#include "ccm1q_raw.h"
extern char source_listing_open __asm__("DAT_004a3a50");
extern int listing_line_offset __asm__("DAT_004a3a44");
extern SdsCompilerActionCandidate *__cdecl add_listing_line(unsigned int a1) __asm__("FUN_004086f9");
extern int listing_last_line __asm__("DAT_004a3a48");
extern FILE *asm_output __asm__("DAT_004a26c0");
SdsCompilerActionCandidate *__cdecl listing_source_line(unsigned int source_line) __asm__("FUN_00419406");

SdsCompilerActionCandidate *__cdecl listing_source_line(unsigned int source_line)
{
  SdsCompilerActionCandidate *result; // eax

  result = (SdsCompilerActionCandidate *)source_listing_open;
  if ( source_listing_open && asm_output )
  {
    if ( source_line != -1 )
      source_line += listing_line_offset;
    result = (SdsCompilerActionCandidate *)source_line;
    if ( listing_last_line < source_line )
      return add_listing_line(source_line);
  }
  return result;
}
