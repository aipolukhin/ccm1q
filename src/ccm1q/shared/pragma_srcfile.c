#include "compiler_abi.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "source_listing.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl ccm_scan_token(unsigned char *, int);
extern unsigned int __cdecl token_decimal_value(unsigned char *, int);
extern unsigned int __cdecl scan_signed_decimal(unsigned char *);
extern unsigned int __cdecl listing_source_line(int);
extern int diagnostic_position;
extern SdsAction *add_listing_suspend();
extern char home_frames_wanted;
extern char source_listing_open;
extern char presumed_name_known;
extern int __cdecl malloc_or_fatal(size_t Size);
extern int include_stack;
extern int unit_symbol;
extern char labels_used;
extern int presumed_name_depth;
extern SdsAction *add_listing_resume();
extern int close_unit_symbol(void);
extern void __cdecl lib_free(void *Block);
extern char source_file_name;
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
extern int __cdecl join_path(char *Str, char *Source);
extern char srcpath_directory;
extern int __cdecl is_absolute_path(char *Str);
extern SdsAction *__cdecl bb_aopen(char *Source);
extern int __cdecl begin_unit(char *Source, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_srcfile[];
short pragma_srcfile();

short pragma_srcfile()
{
  bool depth_edge; // cf
  char file_name[1028];
  int entering;
  int token;
  unsigned char token_record[56];
  unsigned char line_word[4];
  CcmIncludeEntry *include_entry;
  char *listing_path;

  CCM1Q_LOW_U16(token) = ccm_scan_token(token_record, SCANNER_DIRECTIVE);
  if ( (unsigned short)token == TOKEN_NUMBER_TEXT )
  {
    entering = token_decimal_value(token_record, 0x7FFFFFFF);
    CCM1Q_LOW_U16(token) = scan_signed_decimal(line_word);
    if ( (unsigned short)token == TOKEN_NUMBER_TEXT )
    {
      CCM1Q_LOW_U16(token) = ccm_scan_token(token_record, SCANNER_DIRECTIVE);
      if ( (unsigned short)token == TOKEN_STRING_LITERAL && token_record[16] == 34 )
      {
        if ( entering )
        {
          bool suspend_listing = home_frames_wanted && source_listing_open && (compiler_options.force_listing_source_updates || !presumed_name_known);
          if ( suspend_listing )
          {
            if ( entering == 1 )
              listing_source_line(diagnostic_position);
            add_listing_suspend();
          }
          include_entry = (CcmIncludeEntry *)malloc_or_fatal(sizeof(*include_entry));
           
          include_entry->previous = include_stack;
          include_entry->unit_symbol = unit_symbol;
          include_entry->labels_used = labels_used;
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
          if ( home_frames_wanted && source_listing_open && (compiler_options.force_listing_source_updates || !presumed_name_known) )
          {
             
            listing_source_line(-1);
            add_listing_resume();
          }
          close_unit_symbol();
          unit_symbol = include_entry->unit_symbol;
          labels_used = include_entry->labels_used;
          include_stack = include_entry->previous;
          lib_free(include_entry);
          if ( !presumed_name_known )
            source_file_name = 0;
        }
        copy_string_token((SdsScannedTokenText *)token_record, file_name, 1026);
        if ( home_frames_wanted && (compiler_options.force_listing_source_updates || !presumed_name_known) )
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
          begin_unit(file_name, presumed_name_known);
        CCM1Q_LOW_U16(token) = ccm_scan_token(token_record, SCANNER_DIRECTIVE);
        if ( (unsigned short)token == TOKEN_LINE_BREAK )
          return token;
      }
    }
  }
invalid_srcfile:
  ccm_raw_template_message(str_invalid_pragma_srcfile);
  return token;
}
