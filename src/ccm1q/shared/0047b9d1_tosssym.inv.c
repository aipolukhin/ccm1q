/* Inverse of tosssym (0047b9d1), from its code: along the internal symbols (word 0) each one
   without flag 8 (+8): class 1 with flag 2 checks a function's descriptor (a warning when
   descriptor_count_applies refuses it), class 1 otherwise writes ".FREF<label>,<number>"
   for its flag 0x20 (+10) and gets flag 8; class 8 / 16 without a scope (+0x10) and flag 1
   under opt_32 has a function's parameters unmarked (unmark_parameters) when its descriptor
   has flag 2; classes 114, 116, 118, 120 get flag 8 without opt_32; the others (and 8 / 16
   with a scope or flag 1) get flag 8 unless kept: under opt_32, for 112, or without a scope
   with flag 1 they are kept, and then under opt_34 the classes 32..79 get it, 56 and
   64..79 also their next one, which is then passed.  So the flags 8 before, the text and
   the trace (the unmark records) are a member when that walk on them gives the flags now,
   the .FREF lines (put_label's and format_number's inverses) and the unmarks in order
   (inv_tosssym_member: 1, or 0; -1 for the fatal template errors' cases). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *internal_symbol_head_toss __asm__("DAT_004bcc28");
extern char opt_32_toss __asm__("DAT_004be672");
extern char opt_34_toss __asm__("DAT_004be674");
extern char str_fref_toss[] __asm__("s_.FREF_004ae4d8");

/* the walk's own reads, in its order: header_is_function's record, then the descriptor's */
static int read_function(const InvDriverCall *calls, int count, int *k, const unsigned char *type, const unsigned int **descriptor)
{
  *descriptor = 0;
  if ( *k >= count || calls[*k].kind != INV_DRIVER_IS_FUNCTION || calls[*k].a != (unsigned int)type )
    return -2;
  if ( !calls[(*k)++].value )
    return 0;
  if ( *k >= count || calls[*k].kind != INV_DRIVER_DESCRIPTOR || calls[*k].a != (unsigned int)type )
    return -2;
  *descriptor = (const unsigned int *)calls[(*k)++].value;
  return 1;
}

/* descriptor_count_applies by its rule (its inverse: 0 exactly for flag 2 without a count) */
static int count_applies(unsigned int word)
{
  return !(word & 2) || (word & 0x1fffc);
}
int inv_tosssym_member(const unsigned char *flags8_before, int symbols, const char *text, const InvDriverCall *calls, int count)
{
  const unsigned int *symbol, *next;
  unsigned int want_flags;
  int n = 0, k = 0, cls, scope, keep;
  for ( symbol = internal_symbol_head_toss; symbol; symbol = next, ++n )
  {
    const unsigned char *b = (const unsigned char *)symbol;
    int set = 0;
    if ( n >= symbols )
      return -1;
    next = (const unsigned int *)symbol[0];
    if ( flags8_before[n] )
    {
      if ( !(b[8] & 8) )
        return 0;
      continue;
    }
    cls = (signed char)b[20], scope = *(const unsigned short *)(b + 16);
    if ( cls == 1 )
    {
      if ( !(b[8] & 2) )
      {
        if ( b[10] & 0x20 )   /* (".FREF<label>,<number>\n") */
        {
          int m = (int)strlen(str_fref_toss), got, number, length = (int)strlen((const char *)b + 48);
          if ( strncmp(text, str_fref_toss, (unsigned int)m) || text[m] != '_' || strncmp(text + m + 1, (const char *)b + 48, (unsigned int)length) )
            return 0;   /* (put_label's text: '_' and the name) */
          text += m + 1 + length;
          if ( *text++ != ',' || (got = inv_format_number(text, &number)) < 0 || (unsigned int)number != symbol[1] || text[got] != '\n' )
            return 0;
          text += got + 1;
        }
        set = 1;
      }
      else
      {
        const unsigned int *descriptor;
        int is_function = read_function(calls, count, &k, b + 24, &descriptor);
        if ( is_function == -2 )
          return 0;
        if ( is_function && !descriptor )
          return -1;
      }
    }
    else if ( (cls == 8 || cls == 16) && !scope && !(b[8] & 1) )
    {
      const unsigned int *descriptor;
      int is_function = opt_32_toss ? read_function(calls, count, &k, b + 24, &descriptor) : 0;
      if ( is_function == -2 )
        return 0;
      if ( is_function )
      {
        if ( !descriptor || !count_applies(descriptor[1]) )
          return -1;
        if ( descriptor[1] & 2 )
        {
          if ( k >= count || calls[k].kind != INV_DRIVER_UNMARK || calls[k].a != (unsigned int)(b + 24) )
            return 0;
          ++k;
        }
      }
    }
    else if ( cls == 114 || cls == 116 || cls == 118 || cls == 120 )
      set = !opt_32_toss;
    else
    {
      keep = opt_32_toss || cls == 112 || (!scope && (b[8] & 1));
      if ( !keep )
        set = 1;
      else if ( opt_34_toss && cls >= 32 && cls <= 79 )
      {
        set = 1;
        if ( cls == 56 || (cls >= 64 && cls <= 79) )
        {
          if ( !next )
            return -1;
          if ( !(((const unsigned char *)next)[8] & 8) )
            return 0;
          next = (const unsigned int *)next[0], ++n;   /* (the next one flagged and passed) */
        }
      }
    }
    want_flags = set ? 8u : 0u;
    if ( (b[8] & 8) != want_flags )
      return 0;
  }
  return k == count && !*text;
}
