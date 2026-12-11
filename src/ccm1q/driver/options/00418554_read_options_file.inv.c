/* Inverse of read_options_file (00418554), from its code: the options file is opened
   (ccm1q_open_output with its mode), its size taken (stream_size: below 0x84 the "bad options
   file" fatal message, a trap stub: -1), the rest allocated (malloc_or_fatal), the 0x80-byte
   options block and the rest read (read_fully twice), the stream closed (close_stream_slot);
   a block without the magic word is the fatal message (-1).  The rest is walked by
   next_option_string from its start: the output file name, the listing file name, the target
   specification (parse_target_spec with 'V', else trgt_init(0, -1)), then option letters up
   to a 0: 'r' a reserved register (reserve_register_option with 'r' and its string), 'l'
   home frames wanted (its string skipped), 'L' a region name (region_name_option with 'L'
   and its string), 'a' a header line (header_line_option), 'M' memory settings
   (read_memory_option, call at 00418717). Empty 'a' records retain their input
   NUL as text. Unknown letters and empty 'L', 'M' or 'r' give a fatal diagnostic (-1);
   the walk must end at the rest's last byte.  The block's words then set the flags (opt_1e:
   set_word_4b59c4; the keep-output flag, the opt_14 / opt_15 copies, the block's first word
   as the warning mask, the warning classes, and opt_08 as the symbol length limit, at most
   254, with its flag).  So the
   trace (the file calls', the strings' (each with its cursor before and after), the target
   and the options' records) and the state after give the file: the block's 0x80 bytes and
   the rest's bytes (inv_read_options_file_member: 1, the file image's two parts; 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char options_block_read[0x80] __asm__("DAT_004be640");
extern int opt_7c_magic_read __asm__("DAT_004be6bc");
extern unsigned int output_file_name_read __asm__("DAT_004a26c8");
extern unsigned int listing_file_name_read __asm__("DAT_004a26cc");
extern char output_file_given_read __asm__("DAT_004a26b4");
extern char home_frames_wanted_read __asm__("DAT_004be700");
extern char opt_1e_read __asm__("DAT_004be65e");
extern char keep_output_flag_read __asm__("DAT_004a26ac");
extern char opt_35_read __asm__("DAT_004be675");
extern char opt_14_copy_read __asm__("DAT_004b58b4");
extern char opt_14_read __asm__("DAT_004be654");
extern char opt_15_copy_read __asm__("DAT_004b58b8");
extern char opt_15_read __asm__("DAT_004be655");
extern int options_warning_mask_read __asm__("DAT_004b58bc");
extern int enabled_warning_classes_read __asm__("DAT_004b58c0");
extern int opt_04_read __asm__("DAT_004be644");
extern short opt_08_read __asm__("DAT_004be648");
extern unsigned short symbol_length_limit_read __asm__("DAT_004a2764");
extern char symbol_length_set_read __asm__("DAT_004a2768");
extern unsigned int option_cursor_read __asm__("DAT_004a27a0");

/* one next_option_string record at *k from the cursor: its string (0 for an empty one) */
static int string_at(const InvDriverCall *calls, int count, int *k, unsigned int *cursor, unsigned int end, unsigned int *string)
{
  if ( *k >= count || calls[*k].kind != INV_DRIVER_NEXT_OPTION || calls[*k].a != *cursor
       || calls[*k].out <= *cursor || calls[*k].out > end )
    return 0;
  *string = calls[*k].value, *cursor = calls[(*k)++].out;
  return 1;
}

int inv_read_options_file_member(const char *file_name, short value, const InvDriverCall *calls, int count, InvOptionsFileImage *image)
{
  unsigned int rest, rest_size, end, cursor, first, second, target, text;
  int k = 0;
  if ( count < 6 || calls[0].kind != INV_DRIVER_OPEN_FILE || calls[0].a != (unsigned int)file_name || calls[1].kind != INV_DRIVER_STREAM_SIZE
       || calls[1].a != calls[0].value )
    return 0;
  if ( calls[1].value == 0xffffffffu || calls[1].value < 0x84 )
    return -1;
  rest_size = calls[1].value - 0x80;
  if ( calls[2].kind != INV_DRIVER_ALLOCATE || calls[2].a != rest_size || calls[3].kind != INV_DRIVER_READ_FULLY || calls[3].a != (unsigned int)options_block_read
       || calls[3].b != 0x80 || calls[3].c != 1 || calls[3].d != calls[0].value || !calls[3].value || calls[4].kind != INV_DRIVER_READ_FULLY
       || calls[4].a != calls[2].value || calls[4].b != 1 || calls[4].c != rest_size || calls[4].d != calls[0].value || !calls[4].value
       || calls[5].kind != INV_DRIVER_CLOSE_STREAM )
    return calls[3].kind == INV_DRIVER_READ_FULLY && (!calls[3].value || (calls[4].kind == INV_DRIVER_READ_FULLY && !calls[4].value)) ? -1 : 0;
  if ( opt_7c_magic_read != 322376978 )
    return -1;
  rest = calls[2].value, cursor = rest, k = 6;
  end = rest + rest_size;
  if ( !rest || end < rest )
    return 0;
  if ( !string_at(calls, count, &k, &cursor, end, &first)
       || !string_at(calls, count, &k, &cursor, end, &second)
       || !string_at(calls, count, &k, &cursor, end, &target) )
    return 0;
  if ( output_file_name_read != first || listing_file_name_read != second || output_file_given_read != (first != 0) )
    return 0;
  if ( target )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_PARSE_TARGET || calls[k].a != 86 || calls[k].b != target )
      return 0;
  }
  else if ( k >= count || calls[k].kind != INV_DRIVER_TRGT_INIT || calls[k].a || calls[k].b != 0xffffffffu )
    return 0;
  ++k;
  while ( cursor < end && *(const unsigned char *)cursor )
  {
    unsigned char letter = *(const unsigned char *)cursor++;
    unsigned int argument = cursor;
    if ( letter != 'r' && letter != 'l' && letter != 'L' && letter != 'a' && letter != 'M' )
      return -1;
    if ( !string_at(calls, count, &k, &cursor, end, &text) )
      return 0;
    if ( !text && (letter == 'L' || letter == 'M' || letter == 'r') )
      return -1;
    if ( letter == 'r' )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_RESERVE_OPTION || calls[k].a != 'r' || calls[k].b != text )
        return 0;
      ++k;
    }
    else if ( letter == 'a' )   /* (a header line: header_line_option with 'a') */
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_HEADER_OPTION || calls[k].a != 'a'
           || calls[k].b != argument || calls[k].value != argument )
        return 0;
      ++k;
    }
    else if ( letter == 'L' )   /* (a region name: region_name_option with 'L') */
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_REGION_OPTION || calls[k].a != 'L' || calls[k].b != text || calls[k].value )
        return 0;
      ++k;
    }
    else if ( letter == 'M' )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_MEMORY_OPTION || calls[k].a != 'M' || calls[k].b != text )
        return 0;
      ++k;
    }
    else if ( !home_frames_wanted_read )
      return 0;
  }
  if ( cursor != end - 1 || option_cursor_read != cursor )
    return -1;
  if ( opt_1e_read )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_SET_WORD || calls[k].a )
      return 0;
    ++k;
  }
  if ( k != count || keep_output_flag_read != opt_35_read || opt_14_copy_read != opt_14_read || opt_15_copy_read != opt_15_read
       || options_warning_mask_read != *(const int *)options_block_read || enabled_warning_classes_read != opt_04_read || value != opt_08_read )
    return 0;
  if ( opt_08_read && (symbol_length_limit_read != ((unsigned short)opt_08_read >= 255 ? 254 : (unsigned short)opt_08_read) || symbol_length_set_read != 1) )
    return 0;
  image->block = options_block_read, image->rest = (const unsigned char *)rest, image->rest_size = rest_size;
  return 1;
}
