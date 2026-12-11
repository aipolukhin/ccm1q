/* Inverse of begin_source_file (0041b290), from its code: the scanner state is reset (the
   saved position, the presumed name flag and depth, the listing marks, the token buffers:
   the first scanned, the second spare; the directory and both names emptied), the source
   stream set at line 1 (set_source_stream), the presumed source named (set_presumed_source),
   the keyword buckets built for the mode (build_keyword_buckets), the first token read and
   given back (get_token, unget_token_words); the names, the name flag and the position are
   saved; the value the directory's first byte when one was set, else the working directory
   got into it (the C library's getcwd).  So the trace (the five calls' records) and the
   state after (the saved copies equal to the current ones, the two buffers) give the
   arguments; the state the reset overwrites is any (inv_begin_source_file_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char presumed_file_name_begin[] __asm__("DAT_004a2e30");
extern char source_file_name_begin[] __asm__("DAT_004a3238");
extern char saved_presumed_name_begin[] __asm__("DAT_004be0d0");
extern char saved_source_file_name_begin[] __asm__("DAT_004bdcc0");
extern char presumed_name_known_begin __asm__("DAT_004bdcb5");
extern char saved_name_known_begin __asm__("DAT_004bdcb4");
extern int diagnostic_position_begin __asm__("DAT_004bdcac");
extern int diagnostic_position_alternate_begin __asm__("DAT_004bdcb0");
extern unsigned int scanned_token_begin __asm__("DAT_004a2e1c");
extern unsigned int spare_token_begin __asm__("DAT_004b7428");
extern unsigned char first_token_buffer_begin[] __asm__("DAT_004b7430");
extern unsigned char second_token_buffer_begin[] __asm__("DAT_004b7468");
extern char srcpath_directory_begin[] __asm__("DAT_004a3640");
int inv_begin_source_file_member(unsigned int source_stream, const char *presumed_source, int keyword_mode, unsigned int value, const InvDriverCall *calls,
                                 int count)
{
  unsigned int first = (unsigned int)first_token_buffer_begin, second = (unsigned int)second_token_buffer_begin;
  if ( count != 5 || calls[0].kind != INV_DRIVER_SOURCE_STREAM || calls[0].a != source_stream || calls[0].b != 1 || calls[1].kind != INV_DRIVER_PRESUMED
       || calls[1].a != (unsigned int)presumed_source || calls[2].kind != INV_DRIVER_KEYWORD_BUCKETS || (int)calls[2].a != keyword_mode
       || calls[3].kind != INV_DRIVER_GET_TOKEN || calls[4].kind != INV_DRIVER_UNGET_WORDS )
    return 0;
  if ( strcmp(saved_presumed_name_begin, presumed_file_name_begin) || strcmp(saved_source_file_name_begin, source_file_name_begin)
       || saved_name_known_begin != presumed_name_known_begin || diagnostic_position_alternate_begin != diagnostic_position_begin )
    return 0;
  if ( !((scanned_token_begin == first && spare_token_begin == second) || (scanned_token_begin == second && spare_token_begin == first)) )
    return 0;
  return value == (unsigned int)srcpath_directory_begin || value == (unsigned int)(int)srcpath_directory_begin[0];
}
