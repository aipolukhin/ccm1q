/* Inverse of pragma_srcfile (00418f7d), from its code: "#pragma srcfile <entering> <line>
   \"name\"": a number token (ccm_scan_token mode 2, 60) whose value (token_decimal_value) tells
   entering, a signed decimal (scan_signed_decimal, 60), a string token (58, '"'); entering: a
   new include_stack entry (previous cell, unit_symbol, labels_used, listing suspension), the
   presumed name depth one more (known when it was not -1 and is not 1); leaving: the depth one
   less (known when it was not 1 and is not 1), the unit symbol closed (close_unit_symbol), the
   entry's unit_symbol and labels_used back, the entry popped (and freed), the source name
   cleared when not known; the listing (home_frames_wanted with a source listing open, under
   opt_20 or a name not known): the line before entering (listing_source_line for a first
   line) and add_listing_suspend. Leaving flushes the active source (listing_source_line -1)
   under the same listing policy and resumes only a listing suspended by this include;
   then the name copied (copy_string_token 1026); with home_frames_wanted (opt_20 or a name
   not known) its listing opened (bb_aopen) at the name when absolute (is_absolute_path), else
   at join_path's with srcpath (none: no listing), source_listing_open so; entering begins the included unit
   (begin_unit in include mode if the top-level output is already open or the name is known);
   the end of the line (55) the value; another token an
   invalid pragma (a trap stub, -1).  So the trace and the states before and after give the
   pragma's case (inv_pragma_srcfile_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "source_listing.h"
extern char home_frames_wanted_srcfile __asm__("DAT_004be700");
extern char opt_20_srcfile __asm__("DAT_004be660");

static const InvDriverCall *take(const InvDriverCall *calls, int count, int *k, int kind)
{
  return *k < count && calls[*k].kind == kind ? &calls[(*k)++] : 0;
}

/* Check the bounded call sequence and include cell of 00418f7d. O(1) time and space. */
int inv_pragma_srcfile_member(int value, const InvDriverCall *calls, int count, const InvSrcfileState *before, const InvSrcfileState *after)
{
  const InvDriverCall *token, *c, *copy;
  int k = 0, entering, depth;
  unsigned int number;
  char known;
  if ( !(token = take(calls, count, &k, INV_DRIVER_SCAN_TOKEN)) || token->b != 2 || (unsigned short)token->value != 60 )
    return -1;
  if ( !(c = take(calls, count, &k, INV_DRIVER_DECIMAL)) || c->a != token->a || c->b != 0x7fffffff )
    return 0;
  number = c->value, entering = number != 0;
  if ( !(c = take(calls, count, &k, INV_DRIVER_SIGNED_DECIMAL)) || (unsigned short)c->value != 60 )
    return -1;
  if ( !(c = take(calls, count, &k, INV_DRIVER_SCAN_TOKEN)) || c->a != token->a || c->b != 2 || (unsigned short)c->value != 58 || (unsigned char)c->c != '"' )
    return -1;
  if ( entering )
  {
    const CcmIncludeEntry *entry;
    int suspend_listing = home_frames_wanted_srcfile && before->listing_open && (opt_20_srcfile || !before->known);
    if ( suspend_listing )
    {
      if ( number == 1 && (k >= count || calls[k].kind != INV_DRIVER_LISTING_LINE || !++k) )
        return 0;
      if ( k >= count || calls[k].kind != INV_DRIVER_UNIT_STEP || calls[k].a != 0x408673 || !++k )
        return 0;
    }
    if ( !(c = take(calls, count, &k, INV_DRIVER_ALLOCATE)) || c->a != sizeof(*entry) || !(entry = (const CcmIncludeEntry *)c->value) )
      return 0;
    if ( after->include_stack != (unsigned int)entry || entry->previous != before->include_stack || entry->unit_symbol != before->unit_symbol
         || entry->labels_used != (unsigned char)before->labels_used || entry->listing_suspended != suspend_listing )
      return 0;
    depth = before->depth + 1, known = before->depth != -1 && depth != 1;
  }
  else
  {
    CcmIncludeEntry entry;
    if ( !before->include_stack )
      return -1;
    memcpy(&entry, before->entry, sizeof(entry));
    depth = before->depth - 1, known = before->depth != 1 && depth != 1;
    if ( home_frames_wanted_srcfile && before->listing_open && (opt_20_srcfile || !known)
         && (!(c = take(calls, count, &k, INV_DRIVER_LISTING_LINE)) || c->a != 0xffffffff) )
      return 0;
    if ( entry.listing_suspended && (!(c = take(calls, count, &k, INV_DRIVER_UNIT_STEP)) || c->a != 0x4086b6) )
      return 0;
    if ( !take(calls, count, &k, INV_DRIVER_CLOSE_UNIT) || after->include_stack != entry.previous || after->unit_symbol != entry.unit_symbol
         || after->labels_used != (char)entry.labels_used || after->source_name != (known ? before->source_name : 0) )
      return 0;
  }
  if ( after->depth != depth || after->known != known )
    return 0;
  if ( !(copy = take(calls, count, &k, INV_DRIVER_COPY_STRING)) || copy->a != token->a || copy->c != 1026 )
    return 0;
  if ( home_frames_wanted_srcfile && (opt_20_srcfile || !known) )
  {
    int opened;
    if ( !(c = take(calls, count, &k, INV_DRIVER_IS_ABSOLUTE)) || c->a != copy->b )
      return 0;
    opened = k < count && calls[k].kind == INV_DRIVER_UNIT_STEP && calls[k].a == 0x4085a6;
    if ( (c->value && (!opened || calls[k].b != copy->b)) || after->listing_open != opened )   /* (a relative name: join_path's, none without a listing) */
      return 0;
    k += opened;
  }
  else if ( after->listing_open != before->listing_open )
    return 0;
  if ( entering && (!(c = take(calls, count, &k, INV_DRIVER_BEGIN_UNIT))
                    || c->a != copy->b || c->b != (unsigned int)(before->final_output || known)) )
    return 0;
  if ( !(c = take(calls, count, &k, INV_DRIVER_SCAN_TOKEN)) || c->a != token->a || c->b != 2 || (unsigned short)c->value != 55 )
    return -1;
  return k == count && (short)value == 55;
}
