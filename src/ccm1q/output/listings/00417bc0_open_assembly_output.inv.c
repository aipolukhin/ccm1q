/* Inverse of open_assembly_output (00417bc0), from its code: the output name output_file_name
   (none or empty: derive_output_name of output_base_name and ".s", its record; its failure
   the conflict message, refused -1); "-" the standard stream debug_output_file, else the file opened "w"
   (its failure an error), final_output and asm_output it; then emit_target_options'
   lines, emit_source_records' lines, each header line after a tab with a newline, the
   assembler options text when one; the value check_output_stream's (the stream).  So the
   file's text from its start, split by the callees' records (their texts' lengths, the
   target options by their own inverse), the header lines and the options text, and the
   streams after give the name's case (inv_open_assembly_output_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *output_file_name_open __asm__("DAT_004a26c8");
extern char standard_stream_name_open[] __asm__("DAT_004a27e4");
extern FILE debug_output_file_open __asm__("DAT_004b60a0");
extern FILE *final_output_open __asm__("DAT_004a26bc");
extern FILE *asm_output_open __asm__("DAT_004a26c0");
extern int header_line_count_open __asm__("DAT_004a2760");
extern char *header_lines_open[] __asm__("DAT_004b7190");
extern char *assembler_options_text_open __asm__("PTR_DAT_004ae7a8");
extern char target_name_buffer_open[] __asm__("DAT_004bc188");
extern char output_base_name_open[] __asm__("DAT_004bd700");
extern char assembly_suffix_text_open[] __asm__("DAT_004a27e0");

int inv_open_assembly_output_member(const char *text, int value, const InvDriverCall *calls, int count)
{
  const char *name = output_file_name_open;
  int at = 0, k = 0, i;
  char options[2048];
  if ( !name || !*name )   /* (the name made from output_base_name: derive_output_name's record; none: the conflict message) */
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_DERIVE_OUTPUT_NAME || calls[k].a != (unsigned int)output_base_name_open || calls[k].b != (unsigned int)assembly_suffix_text_open )
      return 0;
    if ( !(name = (const char *)calls[k++].value) )
      return -1;   /* (file name conflict: its message, a trap stub) */
  }
  if ( !final_output_open || asm_output_open != final_output_open || (!strcmp(name, standard_stream_name_open)) != (final_output_open == &debug_output_file_open) )
    return 0;
  if ( k >= count || calls[k].kind != INV_DRIVER_TARGET_OPTIONS || (int)calls[k].e >= (int)sizeof(options) )
    return 0;
  memcpy(options, text, calls[k].e), options[calls[k].e] = 0;
  if ( strlen(options) != calls[k].e || !inv_emit_target_options_holds(options, target_name_buffer_open) )
    return 0;
  at += (int)calls[k++].e;
  if ( k >= count || calls[k].kind != INV_DRIVER_EMIT_SOURCE || strlen(text + at) < calls[k].e )
    return 0;
  at += (int)calls[k++].e;
  for ( i = 0; i < header_line_count_open; ++i )
  {
    unsigned int n = strlen(header_lines_open[i]);
    if ( text[at] != '\t' || strncmp(text + at + 1, header_lines_open[i], n) || text[at + 1 + (int)n] != '\n' )
      return 0;
    at += (int)n + 2;
  }
  if ( assembler_options_text_open && *assembler_options_text_open )
  {
    unsigned int n = strlen(assembler_options_text_open);
    if ( strncmp(text + at, assembler_options_text_open, n) )
      return 0;
    at += (int)n;
  }
  return k == count && !text[at] && value == (int)(unsigned int)asm_output_open;
}
