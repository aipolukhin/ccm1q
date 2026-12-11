/* Inverse of skip_white_and_comments (0046bc87), from its code: from the character given (a
   newline: the newline flag, and with the stop flag the end at once; 'c' starts in a block
   comment, 'C' in a line comment) the characters read (source_getc) through white space
   (the runtime's ctype table bit 8; DAT_004b651c above 1: __isctype, -1), block comments
   (a "/*" inside one warned: source_char_line for the position), and line comments (when
   line_comments_allowed), a lookahead after '/' pushed back (src_push); a newline in white
   space with the stop flag ends it, an unterminated comment the message (source_char_line);
   the first other character pushed back; then a newline token (the text "\n", the flag
   DAT_004acae0 1, finish_token_text 55, the value 55) when a newline was met, else a blank
   one (" ", 56).  So the token text state before and the trace of those calls are a member
   when the replay of the automaton gives the calls and the state now (the length, the
   room, the text end and the bytes since the last spill) (inv_skip_white_and_comments_member:
   1, or 0; -1 unmodelled); each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char spill_buffer_white[252] __asm__("DAT_004bd144");
extern unsigned char *text_end_white __asm__("DAT_004bd12c");
extern int room_white __asm__("DAT_004bd130");
extern const unsigned char *token_white __asm__("DAT_004bd134");
extern int multibyte_white __asm__("DAT_004b651c");
extern const unsigned short *ctype_white __asm__("PTR_DAT_004b6310");
extern int newline_token_white __asm__("DAT_004acae0");
#define PENDING 4096
static const InvDriverCall *trace;
static int trace_count, trace_at, broken, room, appended, pending;
static unsigned char *end, *pending_at[PENDING], pending_char[PENDING];
static const InvDriverCall *expect(int kind)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind )
    return broken = broken ? broken : 1, (const InvDriverCall *)0;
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
    room = 249, end = spill_buffer_white + 1, pending = 0, keep(spill_buffer_white, c);
  else
    broken = broken ? broken : 1;
}
static unsigned int next(void)
{
  const InvDriverCall *g = expect(INV_DRIVER_GETC);
  return g ? g->value : 0xfffffffeu;
}
static void pushed(unsigned int c)
{
  const InvDriverCall *p = expect(INV_DRIVER_SRC_PUSH);
  if ( p && p->a != c )
    broken = 1;
}
int inv_skip_white_and_comments_member(int c, int stop, int value, const InvTokenBefore *before, const InvDriverCall *calls, int count)
{
  int newline = 0, state = 0, k, code;
  unsigned int ch = 0;
  const InvDriverCall *f;
  if ( multibyte_white > 1 )
    return -1;
  trace = calls, trace_count = count, trace_at = 0, broken = 0, room = before->room, end = before->text_end, appended = 0, pending = 0;
  if ( c == 10 )
    newline = 1;
  if ( !(c == 10 && stop) )
  {
    if ( c == 99 )
      state = 1;
    if ( c == 67 )
      state = 4;
    for ( ;; )
    {
      if ( broken )
        break;
      ch = next();
      if ( state == 0 )
      {
        if ( ch == 10 )
        {
          newline = 1;
          if ( stop )
            break;
        }
        if ( ch == 47 )
        {
          unsigned int v6 = next();
          if ( v6 == 42 )
          {
            state = 1;
            continue;
          }
          if ( v6 == 47 )
          {
            const InvDriverCall *l = expect(INV_DRIVER_LINE_COMMENTS);
            if ( l && l->value )
            {
              state = 4;
              continue;
            }
          }
          pushed(v6);
        }
        if ( ch < 0x80 && (ctype_white[ch] & 8) )
          continue;
        pushed(ch);
        break;
      }
      if ( state == 1 )
      {
        if ( ch == 0xffffffffu )
        {
          expect(INV_DRIVER_CHAR_LINE), pushed(ch);
          break;
        }
        if ( ch == 47 )
          state = 2;
        else if ( ch == 42 )
          state = 3;
        continue;
      }
      if ( state == 2 )
      {
        if ( ch == 0xffffffffu )
        {
          expect(INV_DRIVER_CHAR_LINE), pushed(ch);
          break;
        }
        if ( ch == 42 )
          expect(INV_DRIVER_CHAR_LINE), state = 3;
        else if ( ch != 47 )
          state = 1;
        continue;
      }
      if ( state == 3 )
      {
        if ( ch == 0xffffffffu )
        {
          expect(INV_DRIVER_CHAR_LINE), pushed(ch);
          break;
        }
        if ( ch == 47 )
          state = 0;
        else if ( ch != 42 )
          state = 1;
        continue;
      }
      /* state 4: a line comment */
      if ( ch == 0xffffffffu )
      {
        pushed(ch);
        break;
      }
      if ( ch != 10 )
        continue;
      newline = 1;
      if ( stop )
        break;
      state = 0;
    }
  }
  append(newline ? 10 : 32);
  code = newline ? 55 : 56;
  if ( !(f = expect(INV_DRIVER_FINISH_TEXT)) || f->a != (unsigned int)code || broken || trace_at != count )
    return broken == 2 ? -1 : 0;
  for ( k = 0; k < pending; ++k )
    if ( *pending_at[k] != pending_char[k] )
      return 0;
  if ( *(const unsigned short *)(token_white + 2) != (unsigned short)(before->length + appended) || room_white != room || text_end_white != end )
    return 0;
  return value == code && (!newline || newline_token_white == 1);
}
