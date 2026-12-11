/* Inverse of open_source_listing (00419702), from its code: any directly replaced stream
   closed and its line counter cleared, the source file opened
   (DAT_004a3a4c, mode DAT_004b5628) and set at the saved offset (DAT_004b71b8:
   stream_seek_checked from the start), or the diagnostic "unable to read '%s'"
   (report_format_0x12: its text in DAT_004beaa0) and the listing flag DAT_004a3a50 0; the
   offset 0 then.  So the state after gives the offset before: the stream's position
   (ftell) when it opened; else any, the name read back from the message (*name, *length:
   between the format's text before and after %s).  1 opened, 2 not, 0 when the state is
   not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern FILE *listing_stream_open __asm__("DAT_004a3a4c");
extern int listing_offset_open __asm__("DAT_004b71b8");
extern char listing_flag_open __asm__("DAT_004a3a50");
extern char unable_format_open[] __asm__("s_unable_to_read_'%s'_004a29b0");
extern char diagnostic_message_open[] __asm__("DAT_004beaa0");
extern long __cdecl ftell_open(FILE *stream) __asm__("_ftell");

int inv_open_source_listing(long *offset_before, const char **name, int *length)
{
  const char *percent = strstr(unable_format_open, "%s");
  unsigned int before = (unsigned int)(percent - unable_format_open), after = (unsigned int)strlen(percent + 2), total = (unsigned int)strlen(diagnostic_message_open);
  *offset_before = 0, *name = 0, *length = 0;
  if ( listing_offset_open )
    return 0;
  if ( listing_stream_open )
    return *offset_before = ftell_open(listing_stream_open), 1;
  if ( listing_flag_open || total < before + after || strncmp(diagnostic_message_open, unable_format_open, before)
       || strcmp(diagnostic_message_open + total - after, percent + 2) )
    return 0;
  *name = diagnostic_message_open + before, *length = (int)(total - before - after);
  return 2;
}
