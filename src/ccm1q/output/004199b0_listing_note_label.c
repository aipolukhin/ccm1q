/* 004199b0 listing_note_label (READ: IDA Pro 9.3 at 004199b0–00419c3f emits a listing row with the identifier, file name, token position and definition marker. The original MSVC byte writes go through the Linux fputc binding.) */
#include "ccm1q_raw.h"
extern char opt_17 __asm__("DAT_004be657");
extern char opt_20 __asm__("DAT_004be660");
extern char position_saved __asm__("DAT_004be4d2");
extern char saved_name_known __asm__("DAT_004bdcb4");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern int token_position __asm__("DAT_004be4d4");
extern char listing_line_cache[] __asm__("DAT_004b71d0");
extern unsigned __int16 *__cdecl format_listing_line_number(unsigned __int16, char *) __asm__("FUN_00492900");
extern FILE *listing_stream __asm__("DAT_004a29e0");
extern int __cdecl lib_fputs(const char *, FILE *) __asm__("_fputs");
extern int __cdecl lib_fputc(int, FILE *) __asm__("_fputc");
extern char saved_source_file_name[] __asm__("DAT_004bdcc0");
extern char saved_presumed_name[] __asm__("DAT_004be0d0");
extern char source_file_name[] __asm__("DAT_004a3238");
extern char presumed_file_name[] __asm__("DAT_004a2e30");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl listing_note_label(char *identifier, int is_definition) __asm__("FUN_004199b0");

int __cdecl listing_note_label(char *identifier, int is_definition)
{
  int listing_status = opt_17;
  const char *line_number_text;
  const char *display_file_name;

  if ( listing_status && !is_definition )
    return listing_status;
  if ( !opt_20 )
  {
    listing_status = position_saved ? saved_name_known : presumed_name_known;
    if ( listing_status )
      return listing_status;
  }

  line_number_text = (const char *)format_listing_line_number(token_position, listing_line_cache);
  while ( *line_number_text == ' ' )
    ++line_number_text;
  lib_fputs(identifier, listing_stream);
  lib_fputc('\t', listing_stream);

  /* The binary uses the source-position snapshot while it is active. */
  if ( position_saved )
    display_file_name = saved_name_known ? saved_source_file_name : saved_presumed_name;
  else
    display_file_name = presumed_name_known ? source_file_name : presumed_file_name;

  lib_fputs(display_file_name, listing_stream);
  lib_fputc('\t', listing_stream);
  lib_fputs(line_number_text, listing_stream);
  lib_fputc('\t', listing_stream);
  lib_fputc(is_definition ? '#' : ' ', listing_stream);
  lib_fputc('\n', listing_stream);
  return check_output_stream((int)listing_stream);
}
