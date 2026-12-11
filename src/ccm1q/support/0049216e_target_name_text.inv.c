/* Inverse of target_name_text (0049216e), from its code: the first processor entry of
   target_table (byte +8 0) allowed by target_family_filter whose magic (+4) is the magic
   without its family's option bits (target_family_masks[byte +9]): its name, then for each
   option entry (byte +8 set) of that family allowed by the filter whose bits (+4) meet the
   magic left, "/" and its name, those bits cleared; no processor entry: "0x%X: unknown target
   magic"; the value the buffer (target_name_buffer).  So the text read back piece by piece
   gives the entries; a magic is a member when they are the ones it selects
   (inv_target_name_text_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int target_table_name[] __asm__("PTR_s_68000_004ab950");
extern unsigned char target_family_filter_name __asm__("DAT_004b5cd0");
extern const unsigned short target_family_masks_name[4] __asm__("DAT_004abb78");
extern char target_name_buffer_name[] __asm__("DAT_004bc188");
extern char str_unknown_target_magic_name[] __asm__("s_0x%X:_unknown_target_magic_004b5d18");

static int allowed(const unsigned char *entry)
{
  return !target_family_filter_name || (entry[10] & target_family_filter_name);
}

int inv_target_name_text_holds(const char *value, unsigned short magic)
{
  const unsigned char *entry = 0;
  const char *text = value, *name;
  int k, n;
  char unknown[64];
  if ( value != target_name_buffer_name )
    return 0;
  for ( k = 0; target_table_name[3 * k]; ++k )
  {
    const unsigned char *e = (const unsigned char *)&target_table_name[3 * k];
    if ( allowed(e) && !e[8] && (magic & ~target_family_masks_name[e[9]]) == *(const unsigned short *)(e + 4) )
    {
      entry = e;
      break;
    }
  }
  if ( !entry )
  {
    snprintf(unknown, sizeof(unknown), str_unknown_target_magic_name, magic);
    return !strcmp(text, unknown);
  }
  name = (const char *)*(const unsigned int *)entry, n = (int)strlen(name);
  if ( strncmp(text, name, (unsigned int)n) )
    return 0;
  text += n;
  for ( k = 0; target_table_name[3 * k]; ++k )
  {
    const unsigned char *e = (const unsigned char *)&target_table_name[3 * k];
    if ( e[8] && e[9] == entry[9] && (*(const unsigned short *)(e + 4) & magic) && allowed(e) )
    {
      name = (const char *)*(const unsigned int *)e, n = (int)strlen(name);
      if ( *text != '/' || strncmp(text + 1, name, (unsigned int)n) )
        return 0;
      text += 1 + n, magic &= (unsigned short)~*(const unsigned short *)(e + 4);
    }
  }
  return !*text;
}
