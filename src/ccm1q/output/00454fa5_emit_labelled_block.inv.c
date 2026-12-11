/* Inverse of emit_labelled_block (00454fa5), from its code: put_label of the name; an
   alignment other than 1 "\tALIGN\t" and its digit (a newline after it with a size); a
   size: PTR_DAT_004ae7b0's text and the number; a newline.  So a text gives the name, the
   alignment (1 without the directive) and the size (0 without): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *align_directive_block __asm__("PTR_s_ALIGN_004ae7ac");
extern char *space_directive_block __asm__("PTR_DAT_004ae7b0");

int inv_emit_labelled_block(const char *text, char *name, int *alignment, unsigned int *size)
{
  unsigned int align = (unsigned int)strlen(align_directive_block), space = (unsigned int)strlen(space_directive_block);
  const char *at, *found;
  int n;
  if ( text[0] != '_' )
    return 0;
  /* the name: up to the alignment directive, the space directive or the newline */
  found = strstr(text, align_directive_block);
  at = found ? found : strstr(text, space_directive_block);
  if ( !at )
    at = strchr(text, '\n');
  if ( !at || at - text - 1 > 2047 )
    return 0;
  memcpy(name, text + 1, (unsigned int)(at - text - 1)), name[at - text - 1] = 0;
  *alignment = 1, *size = 0;
  if ( !strncmp(at, align_directive_block, align) && at[align] >= '0' && at[align] <= '8' && at[align] != '1' )
  {
    *alignment = at[align] - '0', at += align + 1;
    if ( *at == '\n' && strncmp(at + 1, space_directive_block, space) == 0 )
      ++at;   /* (the newline after the alignment with a size) */
  }
  if ( !strncmp(at, space_directive_block, space) )
  {
    at += space;
    if ( (n = inv_put_number(at, size)) < 0 || !*size )
      return 0;
    at += n;
  }
  return !strcmp(at, "\n");
}
