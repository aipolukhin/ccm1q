/* Inverse of t_gdirect (004202de), from its code: the switch value's register (the node's
   +0x1c, register_names); by its type class's size (backend_type_class, class_size_bytes):
   1: "AND.W #0xFF,reg" for a range with bit 0x80, else "EXT.W reg", then the word jump; 2:
   a scaled range fitting 16 bits signed (scale 4 for the long size, else 2) is the word
   jump alone, else "AND.W #0xFFFF,reg" (range bit 0x8000) or "EXT.L reg" and the long jump;
   4: the word jump for such a range, else the long; each jump emit_switch_jump of the label,
   range and register; another size the fatal "t_gdirect".  So the text read (the line, then
   emit_switch_jump's inverse) gives the label, the register and the index size; the class
   (the trace's type class record) gives the size (class_size_bytes's inverse); a range is
   a member when its bits and fit give that line and size (inv_t_gdirect_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const char *register_names_gdirect[] __asm__("PTR_DAT_004abf78");
extern char opt_16_gdirect __asm__("DAT_004be656");
extern short ptrf_option_gdirect __asm__("DAT_004bdb7a");
extern signed char target_cpu_flags_3_gdirect __asm__("DAT_004bd3fc+3");
static int fits16(int value)
{
  int low, high;
  inv_fits_signed(16, &low, &high);
  return value >= low && value <= high;
}
int inv_t_gdirect_holds(const char *text, const unsigned char *node, unsigned int label, int range, const char *value, const InvDriverCall *calls, int count)
{
  static char line[64];
  const char *reg = register_names_gdirect[*(const int *)(node + 28)], *rest = text;
  int size, n, scale = opt_16_gdirect && ptrf_option_gdirect != 2 && (target_cpu_flags_3_gdirect & 0x10) ? 4 : 2, want_size = 'W', got_reg, got_size;
  unsigned int got_label;
  InvValueSet classes;
  if ( count < 1 || calls[0].kind != INV_DRIVER_TYPE_CLASS || calls[0].a != (unsigned int)node )
    return 0;
  for ( size = 1; size <= 4; size <<= 1 )   /* (the class's size: class_size_bytes's preimage holds it) */
  {
    inv_class_size_bytes(size, &classes);
    if ( inv_ccm_is_address_register_id_value_set_has(&classes, (int)calls[0].value) )
      break;
  }
  line[0] = 0;
  if ( size == 1 )
    snprintf(line, sizeof(line), range & 0x80 ? "\tAND.W\t#0xFF,%s\n" : "\tEXT.W\t%s\n", reg);
  else if ( size == 2 )
  {
    if ( !fits16(scale * range) )
      snprintf(line, sizeof(line), range & 0x8000 ? "\tAND.W\t#0xFFFF,%s\n" : "\tEXT.L\t%s\n", reg), want_size = 'L';
  }
  else if ( size == 4 )
    want_size = fits16(scale * range) ? 'W' : 'L';
  else
    return 0;
  n = (int)strlen(line);
  if ( strncmp(rest, line, (unsigned int)n) )
    return 0;
  rest += n;
  return inv_emit_switch_jump(rest, value, &got_label, &got_reg, &got_size) && got_label == label && !strcmp(register_names_gdirect[got_reg], reg)
         && got_size == want_size;
}

/* The generating direction (the decompiler, Phase 12 task 12): t_gdirect's widening of the index before the jump as
   the code has it (formats 004a4730 "AND.W #0xFF,<reg>", 004a4724 "EXT.W <reg>", 004a4750 "AND.W #0xFFFF,<reg>",
   004a4744 "EXT.L <reg>"): 1 when the line is one of them on reg, 0 else.  O(the line) */
int inv_t_gdirect_generate(const char *line, const char *reg)
{
  static const char *const forms[] = {"\tAND.W\t#0xFF,%s", "\tEXT.W\t%s", "\tAND.W\t#0xFFFF,%s", "\tEXT.L\t%s"};
  char text[64];
  int k, n;
  for ( k = 0; k < 4; ++k )
    if ( (n = snprintf(text, sizeof(text), forms[k], reg)), !strncmp(line, text, (unsigned int)n) && (line[n] == 0 || line[n] == '\n') )
      return 1;
  return 0;
}
