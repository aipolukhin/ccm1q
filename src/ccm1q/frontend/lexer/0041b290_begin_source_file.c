/* 0041b290 begin_source_file (READ: resets the scanner state (position, names, token buffers, listing marks), sets the source stream (line 1), the presumed name and the keyword buckets, reads the first token back (get_token, unget_token_words), saves the names and position, and gets the working directory when none is set) */
#include "ccm1q_raw.h"
extern char position_saved __asm__("DAT_004be4d2");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern int presumed_name_depth __asm__("DAT_004a2e28");
extern int listing_line_offset __asm__("DAT_004a3a44");
extern int listing_last_line __asm__("DAT_004a3a48");
extern int scanned_token __asm__("DAT_004a2e1c");
extern _UNKNOWN first_token_buffer __asm__("DAT_004b7430");
extern int spare_token __asm__("DAT_004b7428");
extern _UNKNOWN second_token_buffer __asm__("DAT_004b7468");
extern char srcpath_directory __asm__("DAT_004a3640");
extern char presumed_file_name __asm__("DAT_004a2e30");
extern char source_file_name __asm__("DAT_004a3238");
extern _DWORD __cdecl set_source_stream(int, int) __asm__("FUN_00419770");
extern int __cdecl set_presumed_source(char *Source) __asm__("FUN_00418c10");
extern _DWORD __cdecl build_keyword_buckets(int) __asm__("FUN_0041b404");
extern __int16 get_token() __asm__("FUN_0041b541");
extern int unget_token_words(void) __asm__("FUN_0041ba01");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char saved_presumed_name[1026] __asm__("DAT_004be0d0");
extern char saved_source_file_name[1040] __asm__("DAT_004bdcc0");
extern char saved_name_known __asm__("DAT_004bdcb4");
extern int diagnostic_position_alternate __asm__("DAT_004bdcb0");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char *__cdecl ccm1q_ref_004989c0(char *DstBuf, int SizeInBytes) __asm__("FUN_004989c0");
char *__cdecl begin_source_file(int source_stream, char *presumed_source, int keyword_mode) __asm__("FUN_0041b290");

char *__cdecl begin_source_file(int source_stream, char *presumed_source, int keyword_mode)
{
  char *result; // eax

  position_saved = 0;
  presumed_name_known = 0;
  presumed_name_depth = 0;
  listing_line_offset = 0;
  listing_last_line = 0;
  scanned_token = (int)&first_token_buffer;
  spare_token = (int)&second_token_buffer;
  srcpath_directory = 0;
  presumed_file_name = 0;
  source_file_name = 0;
  set_source_stream(source_stream, 1);
  set_presumed_source(presumed_source);
  build_keyword_buckets(keyword_mode);
  get_token();
  unget_token_words();
  lib_strcpy(saved_presumed_name, &presumed_file_name);
  lib_strcpy(saved_source_file_name, &source_file_name);
  saved_name_known = presumed_name_known;
  diagnostic_position_alternate = diagnostic_position;
  result = (char *)srcpath_directory;
  if ( !srcpath_directory )
    return ccm1q_ref_004989c0(&srcpath_directory, 1026);
  return result;
}
