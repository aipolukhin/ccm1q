/* Inverse of new_label_symbol (00454d7b), from its code: an internal symbol
   (ccm_create_internal_symbol: for class 43 the name DAT_004a7b9c, else none; not hashed)
   of the class, its +0x0c 0, and for a class but 80 its +0x12 halfword the token position's
   (DAT_004be4d4) low half and labels_used set; the symbol returned.  So the symbol gives
   the class (+0x14) checked against the creation (the symbol as ccm_create_internal_symbol
   leaves it but the +0x12 word; its tail before) and the globals: class 80 the word 0
   and labels_used as before, else the token position and labels_used 1.  The class
   argument: 43 with the name, else any with the class byte as its low byte but 43
   (*named).  1, or 0 when it is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int token_position_new_label __asm__("DAT_004be4d4");
extern char labels_used_new_label __asm__("DAT_004bd6f8");
extern char label_name_new_label[4] __asm__("DAT_004a7b9c");
int inv_new_label_symbol(unsigned int *symbol, int *symbol_class, int *named, InvInternalSymbol *created)
{
  unsigned int word_12 = ((unsigned short *)symbol)[9];
  const unsigned int *out = symbol;
  int ok, plain;
  if ( symbol[3] )
    return 0;
  ((unsigned short *)symbol)[9] = 0;   /* (the creation's word back for the time of its check) */
  ok = inv_ccm_create_internal_symbol(&out, created);
  ((unsigned short *)symbol)[9] = (unsigned short)word_12;
  if ( !ok || created->hashed > 0 )
    return 0;
  plain = created->symbol_class == 80;
  if ( plain ? word_12 != 0 : word_12 != (unsigned short)token_position_new_label || labels_used_new_label != 1 )
    return 0;
  *symbol_class = created->symbol_class, *named = created->name != 0;
  return !created->name || (created->symbol_class == 43 && !strcmp(created->name, label_name_new_label));
}
