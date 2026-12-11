/* Inverse of next_char_constant_char (0041ab29), from its code: characters are decoded at
   char_constant_cursor (decode_string_char, the end flag); a decode without the end flag
   gives its character; at a string's end byte the flag is set and the character returned,
   except that a string ('"' as char_constant_quote) followed by another string token (58:
   next_token, else pushed back with unget_token) continues in that token's text (the
   scanned token's +0x11, its cells from +0x0c; the replay path is next_token's trap stub);
   at a cell's end the next cell (char_constant_next_cell) continues, none ending the
   constant with the quote.  So the trace (the decodes' records with the cursor before and
   after, the tokens'), the cursor, the cell and the flag after give the value; a cell taken
   from a token buffer is read in the buffer the cursor points into (one refilled two tokens
   later is not read back) (inv_next_char_constant_char_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int char_constant_cursor_char __asm__("DAT_004b73cc");
extern char char_constant_quote_char __asm__("DAT_004be892");
extern unsigned int char_constant_next_cell_char __asm__("DAT_004b73d4");
extern unsigned char first_token_buffer_char[] __asm__("DAT_004b7430");
extern unsigned char second_token_buffer_char[] __asm__("DAT_004b7468");
int inv_next_char_constant_char_member(const unsigned char *end_flag, unsigned int next_cell_before, int value, const InvDriverCall *calls, int count)
{
  unsigned int cursor, next_cell = next_cell_before;
  int k = 0, decoded;
  if ( count < 1 || calls[0].kind != INV_DRIVER_DECODE_CHAR )
    return 0;
  cursor = calls[0].c;
  for ( ;; )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_DECODE_CHAR || calls[k].a != (unsigned int)&char_constant_cursor_char || calls[k].b != (unsigned int)end_flag
         || calls[k].c != cursor )
      return 0;
    decoded = (int)calls[k].value, cursor = calls[k].e;
    if ( !calls[k++].d )
      return k == count && value == decoded && !*end_flag && char_constant_cursor_char == cursor && char_constant_next_cell_char == next_cell;
    if ( *(const unsigned char *)(cursor - 1) )
    {
      unsigned int buffer;
      if ( char_constant_quote_char != 34 )
        return k == count && value == decoded && *end_flag == 1 && char_constant_cursor_char == cursor && char_constant_next_cell_char == next_cell;
      if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_TOKEN )
        return 0;
      if ( calls[k++].value != 58 )
        return k + 1 == count && calls[k].kind == INV_DRIVER_UNGET_TOKEN && value == decoded && *end_flag == 1 && char_constant_cursor_char == cursor
               && char_constant_next_cell_char == next_cell;
      if ( k >= count || calls[k].kind != INV_DRIVER_DECODE_CHAR )
        return 0;
      cursor = calls[k].c, buffer = cursor - 17;
      if ( buffer != (unsigned int)first_token_buffer_char && buffer != (unsigned int)second_token_buffer_char )
        return 0;
      next_cell = ((const unsigned int *)buffer)[3];
    }
    else
    {
      if ( !next_cell )
        return k == count && value == char_constant_quote_char && *end_flag == 1 && char_constant_cursor_char == cursor && char_constant_next_cell_char == 0;
      cursor = next_cell + 4, next_cell = *(const unsigned int *)next_cell;
    }
  }
}
