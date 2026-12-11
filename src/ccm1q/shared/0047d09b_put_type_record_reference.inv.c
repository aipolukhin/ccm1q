/* Inverse of put_type_record_reference (0047d09b), from its code: none or a record with flag
   8 (+8) writes '0' to asm_output, the value 0; another gets a name id (+0x0c) when it has
   none (ccm_new_internal_name_id, and flag 4 set) and writes its label: the statement label
   with flag 4 (put_stmt_label), else the internal label (put_internal_label); the value 1.
   So the text and the record after give the case: its id and flag 4 kept, or for flag 4 an
   id given now (the counter one past it) to a record without one (flag 4 before any)
   (inv_put_type_record_reference: 1 with the preimages in *kept (the words as they are) and
   *assigned (+0x0c 0 before), 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int internal_label_counter_type_record __asm__("DAT_004b70b0");
int inv_put_type_record_reference(const char *text, const unsigned int *record, int value, int *kept, int *assigned)
{
  unsigned int number;
  int n, before, after;
  *kept = *assigned = 0;
  if ( !strcmp(text, "0") )
  {
    *kept = value == 0 && (!record || (((const unsigned char *)record)[8] & 8));
    return *kept;
  }
  if ( value != 1 || !record || (((const unsigned char *)record)[8] & 8) || !record[3] )
    return 0;
  n = ((const unsigned char *)record)[8] & 4 ? inv_put_stmt_label(text, &number) : inv_put_internal_label(text, &number);
  if ( n != (int)strlen(text) || number != record[3] )
    return 0;
  *kept = 1;
  *assigned = (((const unsigned char *)record)[8] & 4) && inv_ccm_new_internal_name_id((int)record[3], &before, &after) == 0
              && internal_label_counter_type_record == (unsigned int)after;
  return 1;
}
