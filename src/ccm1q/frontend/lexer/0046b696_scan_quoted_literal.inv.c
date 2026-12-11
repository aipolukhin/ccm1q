/* Inverse of scan_quoted_literal (0046b696), from its code: 'L' when wide and the quote
   appended to the token text (the token's length +2 one more each, the byte at
   DAT_004bd12c while room is left (DAT_004bd130), else spill_token_text); then the
   characters read (source_getc) to the closing quote: a backslash and the next character
   (not a newline) both appended, the literal not empty; another character appended; a
   newline the error (unless DAT_004a26a4: the message not followed), pushed back
   (src_push 10) and taken as the quote; the value the quote (an empty character literal:
   the error message's value, not read).  So the token text state before and the trace of
   those calls are a member when the replay of the code on them gives the calls and the
   state now: the length, the room, the text end and the bytes since the last spill
   (inv_scan_quoted_literal_member: 1, or 0); each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char spill_buffer_quoted[252] __asm__("DAT_004bd144");
extern unsigned char *text_end_quoted __asm__("DAT_004bd12c");
extern int room_quoted __asm__("DAT_004bd130");
extern const unsigned char *token_quoted __asm__("DAT_004bd134");
#define PENDING 4096
static const InvDriverCall *trace;
static int trace_count, trace_at, broken, room, appended, pending;
static unsigned char *end, *pending_at[PENDING], pending_char[PENDING];
static const InvDriverCall *expect(int kind)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind )
    return broken = 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
static void keep(unsigned char *at, int c)
{
  if ( pending == PENDING )
    broken = 2;
  else
    pending_at[pending] = at, pending_char[pending++] = (unsigned char)c;
}
static void append(int c)
{
  const InvDriverCall *s;
  ++appended;
  if ( --room )
    keep(end++, c);
  else if ( (s = expect(INV_DRIVER_SPILL_TEXT)) && (unsigned char)s->a == (unsigned char)c )
    room = 249, end = spill_buffer_quoted + 1, pending = 0, keep(spill_buffer_quoted, c);
  else
    broken = 1;
}
static int next(void)
{
  const InvDriverCall *g = expect(INV_DRIVER_GETC);
  return g ? (int)g->value : -2;
}
int inv_scan_quoted_literal_member(int quote, int wide, int value, const InvTokenBefore *before, const InvDriverCall *calls, int count)
{
  const InvDriverCall *p;
  int c, nonempty = 0, k;
  trace = calls, trace_count = count, trace_at = 0, broken = 0, room = before->room, end = before->text_end, appended = 0, pending = 0;
  if ( wide )
    append(76);
  append(quote);
  while ( !broken )
  {
    for ( ;; )
    {
      if ( (c = next()) != 92 || broken )
        break;
      if ( (c = next()) == 10 || broken )
        break;
      append(92), append(c), nonempty = 1;
    }
    if ( broken )
      break;
    append(c);
    if ( c == 10 )
    {
      if ( !(p = expect(INV_DRIVER_SRC_PUSH)) || p->a != 10 )
        return 0;
      c = quote;
    }
    if ( quote == c )
      break;
    nonempty = 1;
  }
  if ( broken || trace_at != count )
    return broken == 2 ? -1 : 0;
  for ( k = 0; k < pending; ++k )
    if ( *pending_at[k] != pending_char[k] )
      return 0;
  if ( *(const unsigned short *)(token_quoted + 2) != (unsigned short)(before->length + appended) || room_quoted != room || text_end_quoted != end )
    return 0;
  return (quote == 39 && !nonempty) || value == c;
}
