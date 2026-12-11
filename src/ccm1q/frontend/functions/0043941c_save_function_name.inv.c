/* Inverse of save_function_name (0043941c), from its code: the record's +0x5c the name
   current_function_name saved (backend_save_operand_text: a copy), the value the dialect
   byte; C++ (opt_50) copies the lookup state by 0042ef6c (the inverse returns -1). So the record's +0x5c
   word before is lost (any); now it is a copy of the name (its slot backend_save_operand_text's
   inverse's): inv_save_function_name_holds, 1 when so, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_save_name __asm__("DAT_004be690");
extern char function_name_save[] __asm__("DAT_004be4e0");
int inv_save_function_name_holds(const unsigned int *record, int value)
{
  const char *text;
  int slot;
  if ( opt_50_save_name )
    return -1;
  return value == 0 && inv_backend_save_operand_text((const char *)record[23], &text, &slot) && !strcmp(text, function_name_save);
}
