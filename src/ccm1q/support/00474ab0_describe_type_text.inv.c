/* Inverse of describe_type_text (00474ab0), from its code: "union" for a header of kind 12,
   else "class/struct" with the C++ dialect byte set, "struct" without it.  So the word gives
   the kind back (12 or another) and, for another, the dialect byte
   (inv_describe_type_text_holds: 1 when the header and the dialect give the word, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_describe __asm__("DAT_004be690");
extern char str_union_describe[] __asm__("s_union_004adf28");
extern char str_class_struct_describe[] __asm__("s_class/struct_004adf30");
extern char str_struct_describe[] __asm__("s_struct_004adf40");
int inv_describe_type_text_holds(const unsigned char *aggregate_header, const char *value)
{
  if ( (aggregate_header[0] & 0xf) == 0xc )
    return value == str_union_describe;
  return value == (opt_50_dialect_describe ? str_class_struct_describe : str_struct_describe);
}
