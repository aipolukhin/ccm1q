/* 00418f7d pragma_srcfile (READ: #pragma srcfile <enter> <line> "name": entering pushes an include_stack entry (unit_symbol, labels_used) and begins the included unit (begin_unit include mode); leaving closes its unit symbol and restores the entry; the presumed name depth and known flag; else invalid #pragma srcfile) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
#include "source_listing.h"
extern _DWORD __cdecl ccm_scan_token(_BYTE *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl token_decimal_value(_BYTE *, int) __asm__("FUN_00481a0b");
extern _DWORD __cdecl scan_signed_decimal(_BYTE *) __asm__("FUN_004192ba");
extern _DWORD __cdecl listing_source_line(int) __asm__("FUN_00419406");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern SdsCompilerActionCandidate *add_listing_suspend() __asm__("FUN_00408673");
extern char home_frames_wanted __asm__("DAT_004be700");
extern char source_listing_open __asm__("DAT_004a3a50");
extern char opt_20 __asm__("DAT_004be660");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern int __cdecl malloc_or_fatal(size_t Size) __asm__("FUN_004924d0");
extern int include_stack __asm__("DAT_004a2e20");
extern int unit_symbol __asm__("DAT_004bdb7c");
extern char labels_used __asm__("DAT_004bd6f8");
extern int presumed_name_depth __asm__("DAT_004a2e28");
extern SdsCompilerActionCandidate *add_listing_resume() __asm__("FUN_004086b6");
extern int close_unit_symbol(void) __asm__("FUN_00439d65");
extern void __cdecl ccm1q_ref_00497a60(void *Block) __asm__("FUN_00497a60");
extern char source_file_name __asm__("DAT_004a3238");
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity) __asm__("FUN_00481890");
extern int __cdecl join_path(char *Str, char *Source) __asm__("FUN_00490dbe");
extern char srcpath_directory __asm__("DAT_004a3640");
extern int __cdecl is_absolute_path(char *Str) __asm__("FUN_00490b1b");
extern SdsCompilerActionCandidate *__cdecl bb_aopen(char *Source) __asm__("FUN_004085a6");
extern int __cdecl begin_unit(char *Source, int) __asm__("FUN_00439beb");
extern int final_output __asm__("DAT_004a26bc");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_srcfile[] __asm__("s_invalid_#pragma_srcfile_004a2980");
__int16 pragma_srcfile() __asm__("FUN_00418f7d");

__int16 pragma_srcfile()
{
  bool depth_edge; // cf
  char file_name[1028]; // [esp+Ch] [ebp-450h] BYREF
  int entering; // [esp+410h] [ebp-4Ch]
  int token; // [esp+414h] [ebp-48h]
  _BYTE token_record[56]; // [esp+418h] [ebp-44h] BYREF
  _BYTE line_word[4]; // [esp+450h] [ebp-Ch] BYREF
  CcmIncludeEntry *include_entry;
  char *listing_path; // [esp+458h] [ebp-4h]

  LOWORD(token) = ccm_scan_token(token_record, 2);
  if ( (unsigned __int16)token == 60 )
  {
    entering = token_decimal_value(token_record, 0x7FFFFFFF);
    LOWORD(token) = scan_signed_decimal(line_word);
    if ( (unsigned __int16)token == 60 )
    {
      LOWORD(token) = ccm_scan_token(token_record, 2);
      if ( (unsigned __int16)token == 58 && token_record[16] == 34 )
      {
        if ( entering )
        {
          bool suspend_listing = home_frames_wanted && source_listing_open && (opt_20 || !presumed_name_known);
          if ( suspend_listing )
          {
            if ( entering == 1 )
              listing_source_line(diagnostic_position);
            add_listing_suspend();
          }
          include_entry = (CcmIncludeEntry *)malloc_or_fatal(sizeof(*include_entry));
          *include_entry = (CcmIncludeEntry){include_stack, unit_symbol, labels_used, suspend_listing, 0};
          include_stack = (int)include_entry;
          depth_edge = presumed_name_depth++ == -1;
          presumed_name_known = !depth_edge && presumed_name_depth != 1;
        }
        else
        {
          include_entry = (CcmIncludeEntry *)include_stack;
          if ( !include_entry )
            goto invalid_srcfile;
          depth_edge = presumed_name_depth-- == 1;
          presumed_name_known = !depth_edge && presumed_name_depth != 1;
          if ( home_frames_wanted && source_listing_open && (opt_20 || !presumed_name_known) )
            listing_source_line(-1);
          /* Only the corresponding entry can have queued the listing push. */
          if ( include_entry->listing_suspended )
            add_listing_resume();
          close_unit_symbol();
          unit_symbol = include_entry->unit_symbol;
          labels_used = include_entry->labels_used;
          include_stack = include_entry->previous;
          ccm1q_ref_00497a60(include_entry);
          if ( !presumed_name_known )
            source_file_name = 0;
        }
        copy_string_token((SdsScannedTokenText *)token_record, file_name, 1026);
        if ( home_frames_wanted && (opt_20 || !presumed_name_known) )
        {
          if ( is_absolute_path(file_name) )
            listing_path = file_name;
          else
            listing_path = (char *)join_path(&srcpath_directory, file_name);
          if ( listing_path )
          {
            source_listing_open = 1;
            bb_aopen(listing_path);
          }
          else
          {
            source_listing_open = 0;
          }
        }
        if ( entering )
          begin_unit(file_name, final_output || presumed_name_known);
        LOWORD(token) = ccm_scan_token(token_record, 2);
        if ( (unsigned __int16)token == 55 )
          return token;
      }
    }
  }
invalid_srcfile:
  ccm_raw_template_message(str_invalid_pragma_srcfile);
  return token;
}
