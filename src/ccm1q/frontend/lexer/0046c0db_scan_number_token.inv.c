/* Inverse of scan_number_token (0046c0db), from its code: the first character and then,
   read one by one (source_getc), each letter or digit (the runtime's ctype table
   PTR_DAT_004b6310 bits 0x107; DAT_004b651c above 1: __isctype, not followed, -1), '_',
   the separator byte DAT_004b54ac, '.', or a sign after an e/E appended to the token text:
   the token's length (+2 halfword) one more, the byte stored at DAT_004bd12c while room
   is left (DAT_004bd130), else spilled (spill_token_text); the first other character
   pushed back (src_push), the text finished (finish_token_text 60), the value 60.  So the
   token text state before and the trace of those calls (the characters read, the spills,
   the push, the finish) are a member when the replay of the code on them gives the calls
   and the state now: the length, the room, the text end and the bytes since the last
   spill (inv_scan_number_token_member: 1, or 0); each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char spill_buffer_number[252] __asm__("DAT_004bd144");
extern unsigned char *text_end_number __asm__("DAT_004bd12c");
extern int room_number __asm__("DAT_004bd130");
extern const unsigned char *token_number __asm__("DAT_004bd134");
extern int multibyte_number __asm__("DAT_004b651c");
extern const unsigned short *ctype_number __asm__("PTR_DAT_004b6310");
extern unsigned char separator_number __asm__("DAT_004b54ac");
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
    room = 249, end = spill_buffer_number + 1, pending = 0, keep(spill_buffer_number, c);
  else
    broken = 1;
}
int inv_scan_number_token_member(char first, int value, const InvTokenBefore *before, const InvDriverCall *calls, int count)
{
  const InvDriverCall *g, *p, *f;
  int exponent = 0, k;
  unsigned int c;
  if ( multibyte_number > 1 )
    return -1;
  trace = calls, trace_count = count, trace_at = 0, broken = 0, room = before->room, end = before->text_end, appended = 0, pending = 0;
  append(first);
  for ( ;; )
  {
    if ( !(g = expect(INV_DRIVER_GETC)) )
      return 0;
    c = g->value;
    if ( (c >= 0x80 || !(ctype_number[c] & 0x107)) && c != 95 && separator_number != c && c != 46 && (!exponent || (c != 43 && c != 45)) )
      break;
    append((int)c);
    exponent = c == 69 || c == 101;
  }
  if ( !(p = expect(INV_DRIVER_SRC_PUSH)) || p->a != c || !(f = expect(INV_DRIVER_FINISH_TEXT)) || f->a != 60 || broken || trace_at != count )
    return broken == 2 ? -1 : 0;
  for ( k = 0; k < pending; ++k )
    if ( *pending_at[k] != pending_char[k] )
      return 0;
  return value == 60 && *(const unsigned short *)(token_number + 2) == (unsigned short)(before->length + appended) && room_number == room && text_end_number == end;
}
