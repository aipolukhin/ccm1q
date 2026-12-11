/* 00419702 open_source_listing (BINARY_TAG: opens the listing source file, seeks to the saved offset, or reports "unable to read '%s'") */
#include "ccm1q_raw.h"
extern FILE *source_listing_stream __asm__("DAT_004a3a4c");
extern FILE *__cdecl ccm1q_ref_00497720(const char *FileName, const char *Mode) __asm__("FUN_00497720");
extern char str_read_binary_mode[3] __asm__("DAT_004b5628");
extern int __cdecl stream_seek_checked(FILE *Stream, int Offset, int Origin) __asm__("FUN_004928b0");
extern int ccm1q_ref_004b71b8 __asm__("DAT_004b71b8");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_unable_to_read[] __asm__("s_unable_to_read_'%s'_004a29b0");
extern char source_listing_open __asm__("DAT_004a3a50");
int __cdecl open_source_listing(char *FileName) __asm__("FUN_00419702");

int __cdecl open_source_listing(char *FileName)
{
  int result; // eax

  source_listing_stream = ccm1q_ref_00497720(FileName, str_read_binary_mode);
  if ( source_listing_stream )
  {
    result = stream_seek_checked(source_listing_stream, ccm1q_ref_004b71b8, 0);
  }
  else
  {
    result = report_format_0x12(str_unable_to_read, (int)FileName);
    source_listing_open = 0;
  }
  ccm1q_ref_004b71b8 = 0;
  return result;
}
