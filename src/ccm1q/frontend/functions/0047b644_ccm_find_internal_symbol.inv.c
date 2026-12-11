/* Inverse of ccm_find_internal_symbol (0047b644), from its code: no name (current_function_name
   empty) 0; else along the bucket (identifier_hash of the name) chain (+0x20): a symbol of a
   level (+0x10) below the scope stack top's second halfword with flag 4, or of level 0 with
   flag 8, ends it with 0; with flag 0x10 only level 0 is looked at, else a level on the
   scope stack (its entries' first halfwords to a 0); the first such of the name (strncmp
   +0x30, DAT_004a2764 bytes) whose tag-ness (class +0x14 not 't', 'v', 'x') matches flag 1
   is the value; none 0.  The state is not changed, so the trace (the one identifier_hash
   call) is a member when the walk gives the value (inv_ccm_find_internal_symbol_member: 1,
   or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char function_name_find_symbol[] __asm__("DAT_004be4e0");
extern const unsigned int *identifier_buckets_find_symbol[256] __asm__("DAT_004bc820");
extern const unsigned short *scope_stack_top_find_symbol __asm__("DAT_004bcc24");
extern unsigned short name_length_find_symbol __asm__("DAT_004a2764");
int inv_ccm_find_internal_symbol_member(char flags, const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *symbol;
  if ( !function_name_find_symbol[0] )
    return !count && !value;
  if ( count != 1 || calls[0].kind != INV_DRIVER_HASH || calls[0].a != (unsigned int)function_name_find_symbol || calls[0].value >= 256 )
    return 0;
  for ( symbol = identifier_buckets_find_symbol[calls[0].value]; symbol; symbol = (const unsigned int *)symbol[8] )
  {
    unsigned short level = ((const unsigned short *)symbol)[8];
    if ( (scope_stack_top_find_symbol[1] > level && (flags & 4)) || (!level && (flags & 8)) )
      return !value;
    if ( flags & 0x10 )
    {
      if ( level )
        continue;
    }
    else
    {
      const unsigned short *entry;
      for ( entry = scope_stack_top_find_symbol; *entry != level && *entry; entry += 2 )
        ;
      if ( *entry != level )
        continue;
    }
    if ( !strncmp((const char *)(symbol + 12), function_name_find_symbol, name_length_find_symbol) )
    {
      unsigned char c = ((const unsigned char *)symbol)[20];
      int untagged = c != 116 && c != 118 && c != 120;
      if ( !(flags & 1) == untagged )
        return value == symbol;
    }
  }
  return !value;
}
