/* Inverse of ccm_register_text (00466793), from its code: with shift_registers the
   register's placeholder, else its name (tables of register_count entries).  So a text
   gives the registers whose entry it is (their value set). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *register_placeholders_text[] __asm__("PTR_DAT_004ac0a8");
extern char *register_names_text[] __asm__("PTR_DAT_004abf78");
extern char shift_registers_text __asm__("DAT_004bd6a0");
extern unsigned char register_count_text __asm__("DAT_004ac10c");

int inv_ccm_register_text(const char *text, InvValueSet *registers)
{
  char **table = shift_registers_text ? register_placeholders_text : register_names_text;
  int r;
  registers->except = 0, registers->count = 0;
  for ( r = 0; r < register_count_text && table[r] && registers->count < INV_VALUES; ++r )
    if ( !strcmp(table[r], text) )
      registers->value[registers->count++] = r;
  return registers->count;
}
