/* Inverse of new_valued_label_symbol (00454e17), from its code: an internal symbol
   (ccm_create_internal_symbol: for class 43 the name "" (DAT_004a7ba0), else none; not
   hashed) of the class, its word +0x0c the value, its word +0x12 the token position's
   (DAT_004be4d4) low half, labels_used set; the symbol returned.  So the symbol gives the
   value (+0x0c) and the class (+0x14), checked against the creation (the symbol as
   ccm_create_internal_symbol leaves it but those two words; its tail before) and the
   globals; labels_used before any (1 after).  The class argument: 43 with the name, else
   any with the class byte as its low byte but 43 (*named).  1, or 0 when it is not the
   call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int token_position_label __asm__("DAT_004be4d4");
extern char labels_used_label __asm__("DAT_004bd6f8");
extern char empty_label_name[4] __asm__("DAT_004a7ba0");

int inv_new_valued_label_symbol(unsigned int *symbol, int *value, int *symbol_class, int *named, InvInternalSymbol *created)
{
  unsigned int word_0c = symbol[3], word_12 = ((unsigned short *)symbol)[9];
  const unsigned int *out = symbol;
  int ok;
  if ( labels_used_label != 1 || word_12 != (unsigned short)token_position_label )
    return 0;
  /* the creation's words back for the time of its check */
  symbol[3] = 0, ((unsigned short *)symbol)[9] = 0;
  ok = inv_ccm_create_internal_symbol(&out, created);
  symbol[3] = word_0c, ((unsigned short *)symbol)[9] = (unsigned short)word_12;
  if ( !ok || created->hashed > 0 )
    return 0;
  *value = (int)word_0c, *symbol_class = created->symbol_class, *named = created->name != 0;
  return !created->name || (created->symbol_class == 43 && !strcmp(created->name, empty_label_name));
}
