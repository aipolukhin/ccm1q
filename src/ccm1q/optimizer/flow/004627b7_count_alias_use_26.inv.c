/* Inverse of count_alias_use_26 (004627b7), from its code: the current handle's class use
   (DAT_004b8790: add_alias_class_use, merged or made) set as the expression's
   (set_expression_use), its counter +0x26 one more, the value it.  So the state after
   gives the use (the expression's +0x14) and add_alias_class_use's ways (*classes, the
   ways in *use_ways), the counter before the value less one.  The use, 0 when the state
   is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *current_handle_count_alias_use_26 __asm__("DAT_004b8790");

const unsigned int *inv_count_alias_use_26(unsigned int alias_class, const unsigned int *expression, int value, int *use_ways, InvValueSet *classes)
{
  const unsigned int *use = expression ? (const unsigned int *)expression[5] : 0;
  *use_ways = 0;
  if ( !use )
    return 0;
  if ( (signed char)((const unsigned char *)use)[0x26] != (signed char)value )
    return 0;
  *use_ways = inv_add_alias_class_use(current_handle_count_alias_use_26, alias_class, use, classes);
  return *use_ways ? use : 0;
}
