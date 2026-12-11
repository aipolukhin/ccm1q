/* Inverse of switch_sdirect (00479009, the search-then-direct switch emitter), from its code:
   with cases, the low value (the narrower span's: the signed bound when the range allows it,
   else the unsigned), the selector prepared (switch_prepare: the shift, its base and bias out),
   the entry width by the range's bits (fits_unsigned 8: 1, else 16: 2, else 4) and its masks,
   two labels (ccm_new_internal_name_id: the offsets', then the values'), the search and indexed
   jump (t_gsdirect: the offset directive its value, the value directive out); the offsets label
   in section 0 (select_section, put_internal_label_line, gensym); one offset entry per case
   (gen_tabentry) from the case below the low one down to the first, then from the last down to
   the low one; the values label; one value entry per case (emit_value_table_entry: the value
   prepared like the low one) from the low one to the last, then the earlier ones; the
   alignment line (not a call); without cases the default jump (emit_jump_to_label) unless the
   switch falls into it (falls_into).  So the trace gives the course
   (inv_switch_sdirect_member: 1, 0, or -1 when the low value is no case's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int low_bit_masks_sd[34] __asm__("DAT_004b5550");
extern int sign_bit_masks_sd[34] __asm__("DAT_004b54c8");
extern char default_text_sd[] __asm__("s_;_default_004ae2d8");
extern int branch_always_sd __asm__("DAT_004bc814");
typedef struct
{
  const InvDriverCall *calls;
  int count, k;
} SdState;
static const InvDriverCall *take(SdState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}
#define TAKE(kind) do { if ( !(c = take(s, (kind))) ) return 0; } while ( 0 )
#define NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
/* a value prepared as the code does: masked to the width (sign-extended when its sign bit is
   set), then by the bias kind: -1 the base subtracted then shifted, 0 or 1 shifted then the
   base subtracted (masked), else as is */
static unsigned int prepared(unsigned int value, unsigned int width_mask, unsigned int sign_mask, unsigned int base, unsigned int bias, unsigned int shift, int masked)
{
  if ( masked )
  {
    value &= width_mask;
    if ( value & sign_mask )
      value |= ~width_mask;
  }
  if ( bias == (unsigned int)-1 )
    return ((shift ? (value - base) >> shift : value - base)) & width_mask;
  if ( bias < 2 )
    return width_mask & ((shift ? value >> shift : value) - base);
  return value;
}
static int sdirect(SdState *s, const unsigned int *table, const unsigned int *action, const unsigned int *range)
{
  const InvDriverCall *c;
  unsigned int default_label = ((const unsigned int *)action[10])[3];
  if ( table[15] )
  {
    unsigned int count = table[15], low, shift, base, bias, width, width_mask, sign_mask, offsets, values, offset_directive, value_directive, index, low_index = (unsigned int)-1;
    const unsigned int *chunk;
    unsigned int pass, k;
    if ( range[2] && table[14] - table[13] > table[17] - table[16] )
      low = table[16];
    else
      low = table[13];
    TAKE(INV_DRIVER_SWITCH_PREPARE);
    NEED(c->a == (unsigned int)action && c->d == (unsigned int)range);
    shift = c->value, base = c->e, bias = c->out;
    TAKE(INV_DRIVER_FITS_UNSIGNED);
    NEED(c->a == range[3] && c->b == 8);
    if ( c->value )
      width = 1;
    else
    {
      TAKE(INV_DRIVER_FITS_UNSIGNED);
      NEED(c->a == range[3] && c->b == 16);
      width = c->value ? 2 : 4;
    }
    width_mask = (unsigned int)low_bit_masks_sd[8 * width], sign_mask = (unsigned int)sign_bit_masks_sd[8 * width];
    low = prepared(low, width_mask, sign_mask, base, bias, shift, 1);
    TAKE(INV_DRIVER_NEW_NAME_ID);
    offsets = c->value;
    TAKE(INV_DRIVER_NEW_NAME_ID);
    values = c->value;
    TAKE(INV_DRIVER_T_GSDIRECT);
    NEED(c->a == action[12] && c->b == offsets && c->c == values && c->d == count && c->e == width);
    offset_directive = c->value, value_directive = c->out;
    TAKE(INV_DRIVER_SELECT_SECTION);
    NEED(c->a == 0);
    TAKE(INV_DRIVER_LABEL_LINE);
    NEED(c->a == offsets);
    TAKE(INV_DRIVER_GENSYM);
    NEED(c->a == offsets);
    for ( index = 0, chunk = (const unsigned int *)table[11]; chunk && low_index == (unsigned int)-1; chunk = (const unsigned int *)chunk[0] )
      for ( k = 0; low_index == (unsigned int)-1 && chunk[1] > k; ++k, ++index )
        if ( prepared(chunk[2 * k + 2], width_mask, sign_mask, base, bias, shift, 1) == low )
          low_index = index;
    if ( low_index == (unsigned int)-1 )
      return -1;
    for ( index = low_index; index; --index )
    {
      TAKE(INV_DRIVER_GEN_TABENTRY);
      NEED(c->a == (unsigned int)table && c->b == index - 1 && c->c == offset_directive);
    }
    for ( index = count; low_index < index; --index )
    {
      TAKE(INV_DRIVER_GEN_TABENTRY);
      NEED(c->a == (unsigned int)table && c->b == index - 1 && c->c == offset_directive);
    }
    TAKE(INV_DRIVER_SELECT_SECTION);
    NEED(c->a == 0);
    TAKE(INV_DRIVER_LABEL_LINE);
    NEED(c->a == values);
    for ( pass = 0; pass < 2; ++pass )
      for ( index = 0, chunk = (const unsigned int *)table[11]; chunk; chunk = (const unsigned int *)chunk[0] )
        for ( k = 0; chunk[1] > k; ++k, ++index )
          if ( pass ? low_index > index : low_index <= index )
          {
            TAKE(INV_DRIVER_EMIT_VALUE_ENTRY);
            NEED(c->a == value_directive && c->b == prepared(chunk[2 * k + 2], width_mask, sign_mask, base, bias, shift, 0) && c->c == chunk[2 * k + 2]);
          }
    return 1;
  }
  TAKE(INV_DRIVER_FOLD_STEP);
  NEED(c->a == 0x40a454 && c->b == (unsigned int)action && c->c == action[10]);
  if ( !c->value )
  {
    TAKE(INV_DRIVER_EMIT_JUMP);
    NEED(c->a == (unsigned int)branch_always_sd && c->b == default_label && c->c == (unsigned int)default_text_sd);
  }
  return 1;
}
int inv_switch_sdirect_member(const void *table, const void *action, const void *range, const InvDriverCall *calls, int count)
{
  SdState s;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = sdirect(&s, table, action, range);
  return status == 1 ? s.k == count : status;
}

/* The generating direction (the decompiler, Phase 12 task 12): switch_sdirect inverted at the code, after the bound
   compare: t_gsdirect's search (inv_t_gsdirect_generate: three statements, the values' label, the width and count,
   the default's label), emit_switch_jump's lines over the count register (inv_emit_switch_jump_generate: the offsets'
   label), the offset table labelled so (gen_tabentry, one per case: from the case below the low one down, then from
   the last down to the low one) and the value table labelled the values' (emit_value_table_entry, one per case: from
   the low one up, then the earlier ones; ".ALIGN 2" after an odd end), so offset entry count-1-j is value entry j's
   case.  The cases into out (the table's values prepared like the low one: switch_prepare's base added back; a shift
   not read), the statements read
   (6); 0 when the code is no such search.  O(cases) time, O(1) memory besides out */
int inv_switch_sdirect_generate(const InvOwnerInput *in, const char (*labels)[64], int t, int base, const char *selector, const char *default_label,
                                InvSwitchGen *out)
{
  InvSearch search;
  char table[64], reg[16], label[64];
  int k, offsets, values, extra;
  unsigned int value;
  if ( t + 5 >= in->statements || labels[t][0] || in->successors[2 * (t - 1)] != t || !inv_t_gsdirect_generate(in, labels, t, &search)
       || strcmp(search.default_label, default_label) || strcmp(search.selector, selector) || in->first[t + 4] - in->first[t + 3] != 2
       || !inv_emit_switch_jump_generate(in->line[in->first[t + 3]], in->line[in->first[t + 3] + 1], table, reg) || strcmp(reg, search.count_register)
       || strcmp(labels[t + 4], table) || strcmp(labels[t + 5], search.values) || search.count > INV_SWITCH_CASES - out->cases )
    return 0;
  offsets = in->first[t + 4], values = in->first[t + 5];
  extra = in->first[t + 6] - values - search.count;
  if ( in->first[t + 5] - offsets != search.count || (extra != 0 && !(extra == 1 && !strncmp(in->line[in->first[t + 6] - 1], "\t.ALIGN\t2", 9))) )
    return 0;
  for ( k = 0; k < search.count; ++k )
  {
    if ( !inv_emit_value_table_entry_generate(in->line[values + k], search.width, &value)
         || !inv_gen_tabentry_generate(in->line[offsets + search.count - 1 - k], table, label) )
      return out->cases = 0, 0;
    out->case_[out->cases].value = (int)value + base, snprintf(out->case_[out->cases++].label, sizeof(out->case_[0].label), "%s", label);
  }
  return 6;
}
