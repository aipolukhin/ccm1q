/* Inverse of reserve_register_option (00418893), from its code: the first free slot of
   reserved_register_specs (8 bytes: the register, the section name; -1 free; the 16th the
   fatal "more than 15 -r", a trap stub) taken, the next marked free (-1); the text's name
   (up to its '=') looked up in register_names (folded, the whole name); a bad or empty name
   or a register already reserved (its mask in reserved_register_mask, or no mask) the fatal
   messages (trap stubs); its mask added; the section after '=' (or none) kept; "data_const" /
   "const_data" and "data" make the register a frame base (third_frame_used,
   init_base_register_node), "const" and those two the second frame (second_frame_used,
   init_const_base_register_node).  So the slot's register and section and the mask after
   give the text's name and section (inv_reserve_register_option_holds: 1, or 0; the mask
   before is the mask now without the register's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int reserved_register_specs_option[32] __asm__("DAT_004a26d8");
extern unsigned int reserved_register_mask_option __asm__("DAT_004a26d4");
extern unsigned int register_masks_option[24] __asm__("DAT_004bc490");
extern const char *register_names_option[] __asm__("PTR_DAT_004abf78");
extern char third_frame_used_option __asm__("DAT_004a2794");
extern char second_frame_used_option __asm__("DAT_004a2798");
extern char str_data_const_option[] __asm__("s__data_const_004a28c8");
extern char str_const_data_option[] __asm__("s__const_data_004a28d4");
extern char str_data_option[] __asm__("s__data_004a28e0");
extern char str_const_option[] __asm__("s__const_004a28e8");
int inv_reserve_register_option_holds(const char *text, unsigned int mask_before)
{
  const char *equals = strchr(text, '='), *section = equals ? equals + 1 : 0;
  int length = equals ? (int)(equals - text) : (int)strlen(text), slot, reg, k;
  for ( slot = 0; slot < 16 && reserved_register_specs_option[2 * slot] >= 0; ++slot )
    ;
  if ( slot == 0 || slot >= 16 )
    return 0;
  --slot;   /* (the slot taken: the last used one, the next marked free) */
  reg = reserved_register_specs_option[2 * slot];
  if ( reserved_register_specs_option[2 * slot + 2] != -1 || !register_names_option[reg] || !length )
    return 0;
  for ( k = 0; k < length; ++k )   /* (the name folded, the whole register name) */
    if ( (text[k] | 32) != (register_names_option[reg][k] | 32) )
      return 0;
  if ( register_names_option[reg][length] || !register_masks_option[reg] || (mask_before & register_masks_option[reg])
       || reserved_register_mask_option != (mask_before | register_masks_option[reg]) )
    return 0;
  if ( (const char *)reserved_register_specs_option[2 * slot + 1] != section )
    return 0;
  if ( section && (!strcmp(section, str_data_const_option) || !strcmp(section, str_const_data_option)) )   /* (both bases) */
    return second_frame_used_option && third_frame_used_option && inv_init_const_base_register_node_holds(reg) && inv_init_base_register_node_holds(reg);
  if ( section && !strcmp(section, str_const_option) )   /* (the const base: init_const_base_register_node) */
    return second_frame_used_option && inv_init_const_base_register_node_holds(reg);
  if ( section && !strcmp(section, str_data_option) && !third_frame_used_option )
    return 0;
  return 1;
}
